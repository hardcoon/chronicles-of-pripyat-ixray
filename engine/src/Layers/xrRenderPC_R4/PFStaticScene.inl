// COP_ENGINE_PATCH: COP-ENG-334
// Included only in r__dsgraph_build.cpp to share its exact SSA and distance rules.
#include "../../xrEngine/TaskCpuMode.h"
// COP_ENGINE_PATCH: COP-ENG-343
// COP_ENGINE_PATCH: COP-ENG-344
#include "PFCameraVisibility.h"
#include "../xrRender/FVisual.h"

namespace PFStaticScene
{
    struct Branch
    {
        dxRender_Visual* node;
        u32 planes;
    };
    struct Draw
    {
        dxRender_Visual* node;
        float distanceSq;
        float lod;
    };
    struct Output
    {
        xr_vector<Draw> draws;
        xr_vector<vis_data*> visible;
        u32 cellHits, maskHits;
        bool supported;
        void clear()
        {
            draws.clear();
            visible.clear();
            cellHits = maskHits = 0;
            supported = true;
        }
    };
    struct CameraPass
    {
        u32 frame;
        bool testWalls;
        dxRender_Visual* root;
        Fmatrix transform;
        xr_vector<dxRender_Visual*> forward;
        xr_vector<Branch> branches;
        Output top;
        static constexpr u32 lanes = 16;
        Output results[lanes];
    };

    static CameraPass camera{};
    void Reset()
    {
        camera.root = nullptr;
        camera.forward.clear();
        camera.branches.clear();
        camera.top.clear();
        for (auto& r : camera.results)
            r.clear();
    }

    static bool BaseShader(const char* name)
    {
        return name && !strncmp(name, "deffer_base", 11) && (!name[11] || name[11] == '_');
    }

    static bool RejectWall(dxRender_Visual* v, float d, Output& out)
    {
        const auto hit = PFCameraVisibility::Test(v->vis.box);
        if (hit == PFCameraVisibility::Hit::None ||
            static_cast<Fvisual*>(v)->hasStaticMask() || !v->shader._get())
            return false;
        // The R4 selector is a read of the immutable HQ/LQ entry. Refuse
        // special, tessellated, animated or secondary passes (including E[4]).
        const auto* extra = v->shader->E[4]._get();
        if (extra && extra->flags.bDistort)
            return false;
        auto* e = RImplementation.rimp_select_sh_static(v, d);
        if (!e || e->passes.size() != 1 || e->flags.bLandscape || e->flags.bScopeMask ||
            e->flags.bDistort || e->flags.bEmissive || e->flags.bWmark ||
            e->flags.bStrictB2F || e->flags.iPriority / 2 || !e->passes[0]._get())
            return false;
        const SPass& p = *e->passes[0];
        if (!p.vs._get() || !p.ps._get() || !BaseShader(*p.vs->cName) || !BaseShader(*p.ps->cName) ||
            (p.gs._get() && p.gs->gs) || (p.hs._get() && p.hs->sh) || (p.ds._get() && p.ds->sh))
            return false;
        if (hit == PFCameraVisibility::Hit::Cell)
            ++out.cellHits;
        else
            ++out.maskHits;
        return true;
    }

    // Workers only read the selected pass and the prepared visibility buffers.
    // Random numbers, graph mutation and device calls stay at the ordered join.
    static void Visit(dxRender_Visual* v, u32 planes, const CFrustum& view, Output& out, bool split)
    {
        auto& vis = v->vis;
        if (planes && view.testSAABB(vis.sphere.P, vis.sphere.R, vis.box.data(), planes) == fcvNone)
            return;
        float d;
        const float ssa = CalcSSA(d, vis.sphere.P, v);
        if (ExperimentalFarViewRejectStatic(d, vis.sphere.R, ssa, v->Type))
            return;
        if (Device.dwFrame >= vis.hom_frame)
        {
            // The camera HOM was built with the final matrix before launching tasks.
            if (!RImplementation.HOM.visible(vis.box))
                return;
            out.visible.push_back(&vis);
        }
        switch (v->Type)
        {
        case MT_HIERRARHY:
            for (auto* child : static_cast<FHierrarhyVisual*>(v)->children)
            {
                if (split && (child->Type != MT_HIERRARHY || child->vis.sphere.R <= 128.f))
                    camera.branches.push_back({child, planes});
                else
                    Visit(child, planes, view, out, split);
            }
            break;
        case MT_LOD:
        {
            auto* p = static_cast<FLOD*>(v);
            const float lod = ssa * p->lod_factor;
            if (lod < r_ssaLOD_A)
            {
                if (lod < r_ssaDISCARD)
                    return;
                out.draws.push_back({v, d, lod});
            }
            if (lod > r_ssaLOD_B)
                for (auto* child : p->children)
                    Visit(child, 0, view, out, false);
            break;
        }
        case MT_NORMAL:
        case MT_TREE_ST:
        case MT_TREE_PM:
        case MT_PROGRESSIVE:
            if (ssa > r_ssaDISCARD)
            {
                if (camera.testWalls && v->Type == MT_NORMAL && RejectWall(v, d, out))
                    return;
                out.draws.push_back({v, d, 0.f});
            }
            break;
        default:
            out.supported = false;
            break;
        }
    }

    static void Merge(Output& out)
    {
        for (auto* vis : out.visible)
        {
            vis->hom_frame = Device.dwFrame + ::Random.randI(10, 25);
            vis->hom_tested = Device.dwFrame;
        }
        for (const Draw& d : out.draws)
        {
            if (d.node->Type == MT_LOD)
            {
                auto* n = RImplementation.mapLOD.insertInAnyWay(d.distanceSq);
                n->val.ssa = d.lod;
                n->val.pVisual = d.node;
            }
            else
                RImplementation.r_dsgraph_insert_static(d.node);
        }
    }

    bool Submit(dxRender_Visual* root, const CFrustum& view, bool deferred)
    {
        if (!Enabled() || !root || RImplementation.phase != CRender::PHASE_NORMAL)
            return false;
        if (!deferred)
        {
            // The forward phase clears mapLOD without drawing it. Only materials
            // with priority 1 and the distortion pass need replay.
            if (camera.root != root || camera.frame != Device.dwFrame ||
                memcmp(&camera.transform, &Device.mFullTransform, sizeof(Fmatrix)))
                return false;
            camera.root = nullptr;
            for (auto* v : camera.forward)
                RImplementation.r_dsgraph_insert_static(v);
            return true;
        }

        Reset();
        camera.testWalls = PFCameraVisibility::Begin();
        Visit(root, view.getMask(), view, camera.top, true);
        if (!camera.top.supported)
            return false;
        const u32 n = u32(camera.branches.size());
        const u32 count = _min(CameraPass::lanes, n);
        const auto gather = [&](u32 i)
        {
            TaskCpuMode::Ensure();
            for (u32 j = n*i/count; j < n*(i+1)/count; ++j)
            {
                const auto& b = camera.branches[j];
                Visit(b.node, b.planes, view, camera.results[i], false);
            }
        };
        if (n >= 32)
            xr_parallel_for(0u, count, gather);
        else
            for (u32 i = 0; i < count; ++i)
                gather(i);
        for (u32 i = 0; i < count; ++i)
            if (!camera.results[i].supported)
                return false;

        camera.frame = Device.dwFrame;
        camera.root = root;
        camera.transform = Device.mFullTransform;
        forwardQueue = &camera.forward;
        Merge(camera.top);
        u32 cellHits = camera.top.cellHits, maskHits = camera.top.maskHits;
        for (u32 i = 0; i < count; ++i)
        {
            Merge(camera.results[i]);
            cellHits += camera.results[i].cellHits;
            maskHits += camera.results[i].maskHits;
        }
        forwardQueue = nullptr;
        if (cellHits || maskHits)
            PFCameraVisibility::Report(cellHits, maskHits);
        static bool logged = false;
        if (!logged && n >= 32)
        {
            logged = true;
            Msg("* R4 single-sector static visibility: %u branches, %u task ranges, %u forward", n, count, u32(camera.forward.size()));
        }
        return true;
    }
}
