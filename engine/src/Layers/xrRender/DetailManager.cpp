// DetailManager.cpp: implementation of the CDetailManager class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "VehicleGrassSettings.h"


#include "DetailManager.h"
#include "cl_intersect.h"

#include "../../xrEngine/IGame_Persistent.h"
#include "../../xrEngine/Environment.h"

#if defined(USE_DX11) && !defined(_EDITOR)
#include <algorithm>
#include <charconv>
#include <string_view>

DetailHeightPattern ps_r__detail_height_pattern;

namespace
{
// COP_ENGINE_PATCH: COP-ENG-316 - never perturb the detail placement or game RNG.
float height_noise_corner(int x, int z)
{
	u32 hash = u32(x) * 0x9e3779b1u + u32(z) * 0x85ebca77u + 0x9747b28cu;
	hash ^= hash >> 16;
	hash *= 0x7feb352du;
	hash ^= hash >> 15;
	hash *= 0x846ca68bu;
	hash ^= hash >> 16;
	return float(hash >> 8) * (1.f / 16777215.f);
}

float height_noise(float x, float z)
{
	const int ix = iFloor(x);
	const int iz = iFloor(z);
	const float fx = x - float(ix);
	const float fz = z - float(iz);
	const float u = fx * fx * (3.f - 2.f * fx);
	const float v = fz * fz * (3.f - 2.f * fz);
	const float a = std::lerp(height_noise_corner(ix, iz), height_noise_corner(ix + 1, iz), u);
	const float b = std::lerp(height_noise_corner(ix, iz + 1), height_noise_corner(ix + 1, iz + 1), u);
	return std::lerp(a, b, v);
}

// COP_ENGINE_PATCH: COP-ENG-318
float height_wave_offset(float along, float across)
{
	const float broad = height_noise(along * 0.25f + 17.f, across * 0.60f - 29.f) - 0.5f;
	const float fine = height_noise(along * 0.42f - 37.f, across * 1.18f + 11.f) - 0.5f;
	return 1.2f * broad + 0.42f * fine;
}

// COP_ENGINE_PATCH: COP-ENG-320
float height_wave_mask(float along, float across, float bend)
{
	float phase = along + (0.50f + 0.80f * bend) * height_wave_offset(along, across);
	if (bend > 0.f)
	{
		// Each warp step preserves the order of the wave crests along the main axis.
		const float step = 1.10f * bend;
		phase += step * height_wave_offset(phase, across);
		phase += step * height_wave_offset(phase, across);
	}
	return 0.5f + 0.5f * _cos(PI_MUL_2 * phase);
}

float height_natural_patch_mask(float x, float z)
{
	const float warpX = (height_noise(x * 0.53f + 19.f, z * 0.53f - 43.f) - 0.5f) * 1.15f;
	const float warpZ = (height_noise(x * 0.53f - 31.f, z * 0.53f + 11.f) - 0.5f) * 1.15f;
	const float u = 0.8660254f * x - 0.5f * z + warpX;
	const float v = 0.5f * x + 0.8660254f * z + warpZ;
	const float broad = height_noise(u + 13.f, v - 23.f);
	const float medium = height_noise(u * 2.15f - 41.f, v * 2.15f + 17.f);
	const float fine = height_noise(u * 4.3f + 29.f, v * 4.3f - 15.f);
	const float field = 0.68f * broad + 0.25f * medium + 0.07f * fine;
	const float mask = std::clamp((field - 0.16f) / 0.68f, 0.f, 1.f);
	return mask * mask * (3.f - 2.f * mask);
}
}

void CDetailManager::LoadHeightModels(const IReader& modelTable)
{
	m_height_models.reset();
	string_path path;
	if (!FS.exist(path, "$level$", "level.grass.ltx"))
		return;

	const CInifile ini(path);
	constexpr LPCSTR section = "grass_height";
	if (!ini.line_exist(section, "models_hash") || !ini.line_exist(section, "models"))
		return;

	// The fingerprint covers model order and geometry, but not individual slot placements.
	u64 hash = 14695981039346656037ull;
	const auto bytes = static_cast<const u8*>(modelTable.pointer());
	const auto length = size_t(modelTable.length());
	for (size_t i = 0; i < length; ++i)
		hash = (hash ^ bytes[i]) * 1099511628211ull;
	char fingerprint[17];
	xr_sprintf(fingerprint, "%016llx", static_cast<unsigned long long>(hash));
	const auto expected = ini.r_string(section, "models_hash");
	if (!expected || xr_strcmp(fingerprint, expected) != 0)
	{
		Msg("* Grass height: detail model fingerprint differs (%s); using stock heights", fingerprint);
		return;
	}

	decltype(m_height_models) models;
	const auto modelList = ini.r_string(section, "models");
	if (!modelList)
		return;
	std::string_view ids = modelList;
	for (;;)
	{
		const auto comma = ids.find(',');
		const auto token = ids.substr(0, comma);
		unsigned id = 0;
		const auto result = std::from_chars(token.data(), token.data() + token.size(), id);
		if (result.ec != std::errc{} || result.ptr != token.data() + token.size() ||
			id >= dtH.object_count || id >= models.size() || models.test(id))
		{
			Msg("! Grass height: invalid model list in %s", path);
			return;
		}
		models.set(id);
		if (comma == std::string_view::npos)
			break;
		ids.remove_prefix(comma + 1);
	}
	m_height_models = models;
	Msg("* Grass height: %u eligible detail models (%s)", u32(models.count()), fingerprint);
}

void CDetailManager::ReadHeightPattern()
{
	m_height_pattern = ps_r__detail_height_pattern;
	const float angle = float(m_height_pattern.angle) * (PI / 180.f);
	m_height_direction.set(_cos(angle), _sin(angle));
}

void CDetailManager::UpdateSlotHeights(Slot& slot)
{
	const auto& pattern = m_height_pattern;
	const bool active = pattern.mode != DetailHeightPattern::Mode::Stock;
	const float bend = float(pattern.bend) / 100.f;
	Fbox bounds = slot.stock_bounds;
	bool updated = false;

	for (auto& part : slot.G)
	{
		if (part.id >= m_height_models.size() || !m_height_models.test(part.id) || part.items.empty())
			continue;
		updated = true;
		const auto& model = objects[part.id];
		const float referenceScale = (model.m_fMinScale * 0.5f + model.m_fMaxScale * 0.9f) * 0.5f;
		for (auto& instance : part.items)
		{
			auto& item = *instance;
			item.height_ratio = 1.f;
			if (!active || !(item.scale > EPS) || !(referenceScale > EPS))
				continue;

			float scaleY = pattern.minimum;
			if (pattern.minimum != pattern.maximum)
			{
				const float x = item.pos.x / pattern.size;
				const float z = item.pos.z / pattern.size;
				float mask;
				if (pattern.mode == DetailHeightPattern::Mode::Waves)
				{
					const float along = x * m_height_direction.x + z * m_height_direction.y;
					const float across = z * m_height_direction.x - x * m_height_direction.y;
					mask = height_wave_mask(along, across, bend);
				}
				else if (pattern.mode == DetailHeightPattern::Mode::NaturalPatches)
					mask = height_natural_patch_mask(x, z);
				else
					mask = height_noise(x, z);
				scaleY = std::lerp(pattern.minimum, pattern.maximum, mask);
			}
			scaleY *= referenceScale;
			item.height_ratio = scaleY / item.scale;

			// Cover both the terrain-aligned mesh and the upright SSS terrain variant.
			Fmatrix scale, rotation, transform;
			Fbox box;
			scale.scale(item.scale, scaleY, item.scale);
			rotation.setHPB(item.hpb.x, item.hpb.y, item.hpb.z);
			rotation.translate_over(item.pos);
			transform.mul_43(rotation, scale);
			box.xform(model.bv_bb, transform);
			bounds.merge(box);
			rotation.setHPB(item.hpb.x, 0.f, 0.f);
			rotation.translate_over(item.pos);
			transform.mul_43(rotation, scale);
			box.xform(model.bv_bb, transform);
			bounds.merge(box);
		}
	}

	if (updated)
	{
		slot.vis.clear();
		slot.vis.box = bounds;
		bounds.getsphere(slot.vis.sphere.P, slot.vis.sphere.R);
		m_height_bounds_dirty = true;
	}
}

void CDetailManager::RefreshHeightPattern()
{
	if (!dtFS || m_height_models.none())
		return;

	Device.details_task.wait();
	ReadHeightPattern();
	// Rebuild the cached height and bounds in place. Placement and bend history are retained.
	for (auto& slot : cache_pool)
		if (slot.type == stReady && !slot.empty)
			UpdateSlotHeights(slot);
	Msg("* Grass height: detail cache updated (mode %d)", int(m_height_pattern.mode));
}
#endif

const float dbgOffset			= 0.f;
const int	dbgItems			= 128;

u32			dm_size = 24;
u32 		dm_cache1_line = 12;
u32			dm_cache_line = 49;
u32			dm_cache_size = 2401;
float		dm_fade = 47.5;
u32			dm_current_size = 24;
u32 		dm_current_cache1_line = 12;
u32			dm_current_cache_line = 49;
u32			dm_current_cache_size = 2401;
float		dm_current_fade = 47.5;
float		ps_current_detail_density = 0.6;
float		ps_current_detail_scale = 1.f;

void CDetailManager::SSwingValue::lerp(const SSwingValue& A, const SSwingValue& B, float f)
{
	float fi	= 1.f-f;
	amp1		= fi*A.amp1  + f*B.amp1;
	amp2		= fi*A.amp2  + f*B.amp2;
	rot1		= fi*A.rot1  + f*B.rot1;
	rot2		= fi*A.rot2  + f*B.rot2;
	speed		= fi*A.speed + f*B.speed;
}
//---------------------------------------------------

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDetailManager::CDetailManager()
{
	dtFS 		= 0;
	dtSlots		= 0;
	hw_BatchSize= 0;
#ifndef USE_DX11
	hw_Geom		= 0;
	hw_VB		= 0;
	hw_IB		= 0;
#endif
	m_time_rot_1 = 0;
	m_time_rot_2 = 0;
	m_time_pos	= 0;
	m_global_time_old = 0;

	cache_Alloc();
}

void CDetailManager::cache_Alloc()
{
	dm_size = dm_current_size;
	dm_cache_line = dm_current_cache_line;
	dm_cache1_line = dm_current_cache1_line;
	dm_cache_size = dm_current_cache_size;
	dm_fade = dm_current_fade;
	ps_r__Detail_density = ps_current_detail_density;

	cache_level1.resize(dm_cache1_line, xr_vector<CacheSlot1>(dm_cache1_line));
	cache.resize(dm_cache_line, xr_vector<Slot*>(dm_cache_line));
	cache_pool.resize(dm_cache_size);
}

void CDetailManager::cache_Free()
{
	cache_pool.clear();
	cache.clear();
	cache_level1.clear();
	cache_task.clear();

#ifndef _EDITOR 
	for (CDetail& Objectl : objects)
	{
#else
	for (CDetail* D : objects)
	{
		CDetail& Objectl = *D;
#endif
		for (u32 i = 0; i < 3; ++i)
			for (u32 j = 0; j < 2; ++j)
				Objectl.m_items[i][j].clear();
	}
}

CDetailManager::~CDetailManager()
{
	cache_Free();
}

#ifndef _EDITOR
void CDetailManager::Load()
{
    // COP_ENGINE_PATCH: COP-ENG-171 - immutable settings for this detail worker's lifetime.
    m_grass_settings = {};
    string_path grassConfig;
    if (FS.exist(grassConfig, "$game_config$", "vehicle_grass.ltx"))
    {
        CInifile ini(grassConfig);
        m_grass_settings = ReadVehicleGrassSettings(ini);
    }
    Msg("* Vehicle grass: bend95=%.3fs, recovery_unit=%.3fs, honor_scale_save=%s",
        m_grass_settings.bend_time, m_grass_settings.recovery_time, m_grass_settings.honor_scale_save ? "true" : "false");
	// Open file stream
	if (!FS.exist("$level$","level.details"))
	{
		dtFS	= nullptr;
		return;
	}

	string_path			fn;
	FS.update_path		(fn,"$level$","level.details");
	dtFS				= FS.r_open(fn);

	// Header
	dtFS->r_chunk_safe	(0,&dtH,sizeof(dtH));
	R_ASSERT			(dtH.version == DETAIL_VERSION);
	u32 m_count			= dtH.object_count;

	// Models
	IReader* m_fs		= dtFS->open_chunk(1);
#ifdef USE_DX11
	LoadHeightModels(*m_fs);
	ReadHeightPattern();
#endif
	for (u32 m_id = 0; m_id < m_count; m_id++)
	{
		IReader* S = m_fs->open_chunk(m_id);
		CDetail& dt	= objects.emplace_back();
		dt.Load(S);
		S->close();
	}
	m_fs->close		();

	// Get pointer to database (slots)
	IReader* m_slots	= dtFS->open_chunk(2);
	dtSlots				= (DetailSlot*)m_slots->pointer();
	m_slots->close		();

	// Initialize 'vis' and 'cache'
	cache_Initialize	();

	// Hardware specific optimizations
	hw_Load();

	// swing desc
	// normal
	swing_desc[0].amp1	= pSettings->r_float("details","swing_normal_amp1");
	swing_desc[0].amp2	= pSettings->r_float("details","swing_normal_amp2");
	swing_desc[0].rot1	= pSettings->r_float("details","swing_normal_rot1");
	swing_desc[0].rot2	= pSettings->r_float("details","swing_normal_rot2");
	swing_desc[0].speed	= pSettings->r_float("details","swing_normal_speed");
	// fast
	swing_desc[1].amp1	= pSettings->r_float("details","swing_fast_amp1");
	swing_desc[1].amp2	= pSettings->r_float("details","swing_fast_amp2");
	swing_desc[1].rot1	= pSettings->r_float("details","swing_fast_rot1");
	swing_desc[1].rot2	= pSettings->r_float("details","swing_fast_rot2");
	swing_desc[1].speed	= pSettings->r_float("details","swing_fast_speed");

	render_key = 0;
	calc_key = 1;
}
#endif
void CDetailManager::Unload		()
{
	Device.details_task.wait();
	hw_Unload();

	objects.clear();

	FS.r_close(dtFS);
	dtFS = 0;

	//LVutner: Release buffers	
#ifdef USE_DX11
	for(auto& it : detailBuffer_map)
		_RELEASE(it.second);
	detailBuffer_map.clear();

	for(auto& its : detailSRV_map)
		_RELEASE(its.second);
	detailSRV_map.clear();
#endif		
}

extern ECORE_API float r_ssaDISCARD;

void CDetailManager::UpdateVisibleM()
{
	PROF_EVENT("CDetailManager");
	Fvector		EYE				= RDEVICE.vCameraPosition_saved;
	cache_Update(EYE);
    // COP_ENGINE_PATCH: COP-ENG-170 - bounded snapshot; no live CCar pointers on this worker.
    VehicleGrass::Sphere grassSpheres[VehicleGrass::Capacity];
    u32 grassCount = 0;
    const auto grassTiming = VehicleGrass::Frame(m_grass_settings, Device.fTimeDelta);
#if defined(IXR_WINDOWS) && defined(USE_DX11)
    if (const auto gameModule = GetModuleHandleA("xrGame.dll"))
        if (const auto snapshot = reinterpret_cast<VehicleGrass::Snapshot>(GetProcAddress(gameModule, "xrVehicleGrassSnapshot170")))
            grassCount = snapshot(grassSpheres, VehicleGrass::Capacity, EYE.x, EYE.y, EYE.z, dm_fade + 4.f);
#endif

	PROF_EVENT("UpdateVisibleM");
	CFrustum	View;
	View.CreateFromMatrix		(RDEVICE.mFullTransform_saved, FRUSTUM_P_LRTB + FRUSTUM_P_FAR);
	
	float fade_limit			= dm_fade;	fade_limit=fade_limit*fade_limit;
	float fade_start			= 1.f;		fade_start=fade_start*fade_start;
	float fade_range			= fade_limit-fade_start;
 	float r_ssaCHEAP			= 16*r_ssaDISCARD;

#ifndef _EDITOR 
	for (CDetail& Objectl : objects)
	{
#else
	for (CDetail* D : objects)
	{
		CDetail& Objectl = *D;
#endif
		for (u32 i = 0; i < 3; ++i)
			Objectl.m_items[i][calc_key].clear();
	}

	// Initialize 'vis' and 'cache'
	// Collect objects for rendering
	u32 max_index = dm_cache1_line*dm_cache1_line;
	for (u32 index = 0; index < max_index; index++)
	{
	    u32 _mz = index / dm_cache1_line;
	    u32 _mx = index % dm_cache1_line;
		CacheSlot1& MS = cache_level1[_mz][_mx];
		if (MS.empty)
			continue;

		u32 mask = 0xff;
		u32 res = View.testSAABB(MS.vis.sphere.P, MS.vis.sphere.R, MS.vis.box.data(), mask);
		if (fcvNone==res)
			continue;	// invisible-view frustum

		// test slots
		for (u32 _i=0; _i < dm_cache_count ; _i++)
		{
			Slot& S = **MS.slots[_i];

			// if slot empty - continue
			if (S.empty)
				continue;

			// if upper test = fcvPartial - test inner slots
			if (fcvPartial==res)
			{
				u32 _mask	= mask;
				u32 _res = View.testSAABB(S.vis.sphere.P, S.vis.sphere.R, S.vis.box.data(), _mask);
				if (fcvNone==_res)
					continue;	// invisible-view frustum
			}
#ifndef _EDITOR
			if (!RImplementation.HOM.visible(S.vis))
				continue;	// invisible-occlusion
#endif
			// Add to visibility structures
			// Calc fade factor	(per slot)
			float dist_sq = EYE.distance_to_sqr(S.vis.sphere.P);
			if (dist_sq>fade_limit) continue;
			float alpha = (dist_sq<fade_start)?0.f:(dist_sq-fade_start)/fade_range;
			float alpha_i = 1.f - alpha;
			float dist_sq_rcp = 1.f / dist_sq;
            VehicleGrass::Sphere slotSpheres[VehicleGrass::Capacity];
            u32 slotCount = 0;
            for (u32 i = 0; i < grassCount; ++i)
                if (VehicleGrass::Touches(grassSpheres[i], S.vis.sphere.P.x, S.vis.sphere.P.y, S.vis.sphere.P.z, S.vis.sphere.R))
                    slotSpheres[slotCount++] = grassSpheres[i];

			for (int sp_id=0; sp_id<dm_obj_in_slot; sp_id++)
			{
				SlotPart& sp = S.G[sp_id];
				if (sp.id==DetailSlot::ID_Empty) continue;
#ifndef _EDITOR 
				CDetail& D = objects[sp.id];
#else
				CDetail& D = *objects[sp.id];
#endif
				float R = D.bv_sphere.R;
				float Rq_drcp = R*R*dist_sq_rcp;	// reordered expression for 'ssa' calc

				for (auto& SItem : sp.items)
				{
					CDetail::SlotItem& Item  = *SItem;
                    if (Item.vis_ID != 0 && Item.grass_frame != Device.dwFrame)
                    {
                        auto previous = Item.grass[Item.grass_last_key].current;
                        auto next = previous;
                        VehicleGrass::Update(next, Item.grass_target, Item.grass_keep, Item.pos.x, Item.pos.y, Item.pos.z,
                            slotSpheres, slotCount, grassTiming);
                        if (Item.grass_frame == u32(-1) || Item.grass_frame + 1u != Device.dwFrame) previous = next;
                        Item.grass[calc_key] = {next, previous};
                        Item.grass_last_key = u8(calc_key);
                        Item.grass_frame = Device.dwFrame;
                    }
                    else if (Item.vis_ID != 0 && Item.grass_last_key != calc_key)
                        Item.grass[calc_key] = Item.grass[Item.grass_last_key];
					float scale = Item.scale_calculated = Item.scale*alpha_i;
					float ssa = scale*scale*Rq_drcp;
#if defined(USE_DX11) && !defined(_EDITOR)
					const float heightExtent = std::max(1.f, Item.height_ratio);
					ssa *= heightExtent * heightExtent;
#endif

					if (ssa < r_ssaDISCARD)
						continue;

					u32 vis_id = 0;
					if (ssa > r_ssaCHEAP)
						vis_id = Item.vis_ID;
					D.m_items[vis_id][calc_key].push_back(SItem);
				}
			}
		}
	}
}

void CDetailManager::Render()
{
	PROF_EVENT("Render details");
#ifndef _EDITOR
	if (0 == dtFS)						return;
	if (!psDeviceFlags.is(rsDetails))	return;
	if (!hw_BatchSize)	return;
#endif

	Device.details_task.wait();

	int idx = calc_key;
	render_key = idx;
	calc_key = (idx + 1) % 2;

	static DWORD this_thread_id = 0;
	this_thread_id = GetCurrentThreadId();

	Device.details_task.run
	(
		[this]()
		{
#ifndef _EDITOR
			if (0 == dtFS)						return;
			if (!psDeviceFlags.is(rsDetails))	return;
#endif
			if (this_thread_id != GetCurrentThreadId()) 
			{
				PROF_THREAD("Details async")
			}
			UpdateVisibleM();
		}
	);

#ifndef _EDITOR
	float _factor = g_pGamePersistent->Environment().wind_strength_factor;
	static float factor = _factor;
	static float lastTime = 0.0f;
	float fTimeDelta = Device.fTimeDelta - lastTime; fTimeDelta *= 0.5f;
	factor += clampr(_factor - factor, -fTimeDelta, fTimeDelta);
	lastTime = Device.fTimeDelta;
#else
	float factor = 0.3f;
#endif
	swing_current.lerp(swing_desc[0], swing_desc[1], factor);

	float fDelta = Device.fTimeGlobal - m_global_time_old;

	if (fDelta < 0.0f || fDelta > 1.0f) {
		fDelta = Device.fTimeDelta;
	}

	wave_dir1.set(_sin(m_time_rot_1), 0, _cos(m_time_rot_1), 0).normalize().mul(swing_current.amp1);
	wave_dir2.set(_sin(m_time_rot_2), 0, _cos(m_time_rot_2), 0).normalize().mul(swing_current.amp2);

	m_global_time_old = Device.fTimeGlobal;

	m_time_rot_1 += (PI_MUL_2 * fDelta / swing_current.rot1);
	m_time_rot_2 += (PI_MUL_2 * fDelta / swing_current.rot2);
	m_time_pos += fDelta * swing_current.speed;

	hw_Render();

	if (m_frame_render != Device.dwFrame) {
		m_time_pos_old = m_time_pos;

		wave_dir1_old.set(wave_dir1);
		wave_dir2_old.set(wave_dir2);

		m_frame_render = Device.dwFrame;
	}
}
