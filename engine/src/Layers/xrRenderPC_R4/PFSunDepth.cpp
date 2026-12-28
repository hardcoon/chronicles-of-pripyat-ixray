#include "stdafx.h"
#include "PFSunDepth.h"
#include <unordered_set>
#include "../xrRender/FVisual.h"

// COP_ENGINE_PATCH: COP-ENG-337
// Keep one depth-only copy for the outer sun cascade (16 MiB at 2048).
// Rebuild the caster set from this frame; it is independent of camera HOM.
// Animated, masked, alpha-tested, tree, tessellated and dynamic geometry stays
// in the regular shadow pass, including when a cached projection is used.
namespace PFSunDepth
{
    using namespace R_dsgraph;

    struct Batch
    {
        SVS* vs;
        ID3DPixelShader* ps;
        R_constant_table* constants;
        ID3DState* state;
        STextureList* textures;
        mapNormalItems* items;
        size_t first, end;
    };
    struct Caster
    {
        dxRender_Visual* visual;
        SVS* vs;
        ID3DPixelShader* ps;
        ID3DState* state;
        bool operator==(const Caster& rhs) const
        {
            return visual == rhs.visual && vs == rhs.vs && ps == rhs.ps && state == rhs.state;
        }
    };
    static xr_vector<Batch> batches;
    static xr_vector<Caster> previous, current;
    static ID3D11Texture2D* depth = nullptr;
    static Fmatrix lastProjection;
    static bool validProjection = false;
    static bool failed = false;
    static u32 lastFrame = 0;

    static bool MatchShader(LPCSTR path, u32 expected)
    {
        IReader* reader = FS.r_open("$game_shaders$", path);
        if (!reader)
            return false;
        u32 value = 2166136261u;
        const auto* bytes = static_cast<const u8*>(reader->pointer());
        for (size_t i = 0; i < reader->length(); ++i)
            if (bytes[i] != 13)
                value = (value ^ bytes[i]) * 16777619u;
        FS.r_close(reader);
        return value == expected;
    }

    void Reset()
    {
        _RELEASE(depth);
        previous.clear();
        current.clear();
        batches.clear();
        validProjection = false;
        failed = false;
    }

    // R4 appends its complete permutation key even to unmodified materials.
    // Membership is established from the original level material at load time.
    static std::unordered_set<Shader*> opaque;
    void BeginLevel()
    {
        Reset();
        opaque.clear();
    }

    void RegisterOpaque(Shader* shader)
    {
        if (shader) opaque.insert(shader);
    }

    static bool IsBase(LPCSTR name)
    {
        return name && !strncmp(name, "shadow_base", 11) && (!name[11] || name[11] == '_');
    }

    static void Collect()
    {
        current.clear();
        batches.clear();
        for (auto& vs : RImplementation.mapNormalPasses[0][0])
        {
            if (!vs.key || !IsBase(*vs.key->cName))
                continue;
            for (auto& gs : vs.val)
            for (auto& ps : gs.val)
            {
                if (gs.key || ps.val.hs || ps.val.ds)
                    continue;
                for (auto& cs : ps.val.mapCS)
                for (auto& state : cs.val)
                for (auto& tex : state.val)
                {
                    if (tex.val.empty())
                        continue;
                    const size_t start = current.size();
                    for (auto& item : tex.val)
                    {
                        auto* v = item.pVisual;
                        if (v->Type != MT_NORMAL || static_cast<Fvisual*>(v)->hasStaticMask() ||
                            !opaque.count(v->shader._get()))
                            continue;
                        const auto* sh = v->shader->E[SE_R2_SHADOW]._get();
                        if (!sh || sh->passes.size() != 1 || !sh->passes[0]._get() ||
                            !sh->passes[0]->ps._get() || !IsBase(*sh->passes[0]->ps->cName) ||
                            sh->passes[0]->ps->ps != ps.key || sh->passes[0]->vs._get() != vs.key)
                            continue;
                        current.push_back({v, vs.key, ps.key, state.key});
                    }
                    if (current.size() != start)
                        batches.push_back({vs.key, ps.key, cs.key, state.key, tex.key, &tex.val, start, current.size()});
                }
            }
        }
    }

    void Apply(u32 cascade, const Fmatrix& projection)
    {
        static const bool enabled = !strstr(Core.Params, "-pf_no_sun_cache") &&
            MatchShader("d3d11\\shadow_base.vs.hlsl", 0x56136ca0u) &&
            MatchShader("d3d11\\shadow_base.ps.hlsl", 0x71a0d3bbu);
        if (!enabled || failed || cascade != 2 || RImplementation.Sectors.size() != 1 ||
            RImplementation.o.smapsize > 2048 || RImplementation.phase != CRender::PHASE_SMAP)
            return;

        const bool same = validProjection && Device.dwFrame == lastFrame + 1 &&
            !memcmp(&projection, &lastProjection, sizeof(Fmatrix));
        lastFrame = Device.dwFrame;
        if (!same)
        {
            validProjection = true;
            lastProjection = projection;
            previous.clear();
            return;
        }

        Collect();
        if (current.size() < 64)
        {
            previous.clear();
            return;
        }
        auto* rt = RImplementation.Target->rt_smap_depth._get();
        if (!rt || !rt->pSurface || !rt->pZRT)
            return;
        if (!depth)
        {
            D3D11_TEXTURE2D_DESC desc{};
            rt->pSurface->GetDesc(&desc);
            desc.BindFlags = 0;
            desc.MiscFlags = 0;
            if (FAILED(RDevice->CreateTexture2D(&desc, nullptr, &depth)))
            {
                failed = true;
                Msg("! R4 static sun cache unavailable, using full redraw");
                return;
            }
        }

        const bool reuse = previous == current;
        if (!reuse)
        {
            // Only the verified, position-only shader writes to the fresh depth
            // target at this point. Restore all render states via the backend.
            RCache.set_GS(nullptr);
            RCache.set_HS(nullptr);
            RCache.set_DS(nullptr);
            for (auto& b : batches)
            {
                RCache.set_VS(b.vs);
                RCache.set_PS(b.ps);
                RCache.set_Constants(b.constants);
                RCache.set_States(b.state);
                RCache.set_Textures(b.textures);
                RImplementation.apply_lmaterial();
                for (size_t i = b.first; i < b.end; ++i)
                    current[i].visual->Render(1.f); // Fvisual::Render ignores LOD
            }
            previous.swap(current);
        }
        RContext->OMSetRenderTargets(0, nullptr, nullptr);
        if (reuse)
            RContext->CopyResource(rt->pSurface, depth);
        else
            RContext->CopyResource(depth, rt->pSurface);
        RContext->OMSetRenderTargets(0, nullptr, rt->pZRT);
        for (auto& b : batches)
        {
            // Keep every non-cacheable item, even in a mixed material bucket.
            size_t index = b.first;
            auto& items = *b.items;
            items.erase(std::remove_if(items.begin(), items.end(), [&](const auto& item)
            {
                if (index >= b.end || item.pVisual != previous[index].visual)
                    return false;
                ++index;
                return true;
            }), items.end());
        }
        static bool logged = false;
        if (reuse && !logged)
        {
            logged = true;
            Msg("* R4 static sun depth reused: %u casters", u32(previous.size()));
        }
    }
}
