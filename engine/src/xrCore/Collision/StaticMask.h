#pragma once

// COP_ENGINE_PATCH: COP-ENG-328. A level owns this data for the lifetime of its
// static CDB model. Only the enabled bits change after level loading.
namespace CDB { class MODEL; }
namespace StaticMask
{
	struct Face { u32 id, bit; };
	struct Query
	{
		const Face* first = nullptr;
		u32 count = 0, bits = 0;
		bool skips(u32 id) const
		{
			if (!bits || id < first->id || id > first[count - 1].id) return false;
			const Face* end = first + count;
			const Face* match = std::lower_bound(first, end, id,
				[](const Face& f, u32 key) { return f.id < key; });
			return match != end && match->id == id && (bits & match->bit);
		}
	};
	struct Part
	{
		u32 id, bit, container[6];
		xr_vector<u16> kept;
		bool linked = false;
	};
	void prepare(const CDB::MODEL* owner, u32 cformCRC);
	void release(const CDB::MODEL* owner);
	Query query(const CDB::MODEL* owner);
	// COP_ENGINE_PATCH: COP-ENG-333. Private xrCore key. A reloaded model can
	// occupy the same address with the same bits and local revision.
	struct RayStamp
	{
		u64 model, selection;
		bool operator!=(const RayStamp& r) const { return model != r.model || selection != r.selection; }
	};
	RayStamp ray_stamp(const CDB::MODEL* owner);
	XRCORE_API u32 revision(const CDB::MODEL* owner);
	XRCORE_API Part* part(u32 visualId);
	XRCORE_API void finish();
	XRCORE_API bool active(u32 bit);
	XRCORE_API bool hidden(LPCSTR name);
	XRCORE_API bool set(LPCSTR name, bool enabled);
}
