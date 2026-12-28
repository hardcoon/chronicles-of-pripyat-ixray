// COP_ENGINE_PATCH: COP-ENG-343
// COP_ENGINE_PATCH: COP-ENG-344
// Owned by HOM.cpp. No pointer into level data survives Load. Prepare all
// mutable state on the render thread before the synchronous worker dispatch.
#include "PFCameraVisibility.h"
#include "PFVisibilityMath.h"

namespace PFCameraVisibility
{
    using PFVisibilityMath::V;
    using PFVisibilityMath::Triangle;
    using PFVisibilityMath::Mask;
    using PFVisibilityMath::Cell;
    using PFVisibilityMath::Row;
    static xr_vector<Triangle> triangles;
    static Cell cell;
    static Mask mask;
    static V eye;
    static Fmatrix matrix;
    static u32 revision;
    static bool validCell, validMatrix, reportedCell, reportedMask;

    static V Convert(const Fvector& v) { return {v.x,v.y,v.z}; }
    static bool UseMask()
    {
        static const bool enabled=!strstr(Core.Params,"-pf_no_moc");
        return enabled;
    }
    static bool UseCell()
    {
        static const bool enabled=!strstr(Core.Params,"-pf_no_pvs");
        return enabled;
    }

    static void Reset()
    {
        triangles.clear();
        validCell=validMatrix=reportedCell=reportedMask=false;
        mask.any=cell.any=false;
        revision=0;
    }

    static void Load(IReader* source, IReader* chunk)
    {
        // Only the audited companion: unmasked one-sided MT_NORMAL walls from
        // real level faces (including the alternate Winter visual indices).
        // Never use the original hand-authored HOM or a substituted companion.
        if ((!UseMask() && !UseCell()) || PFLocalHOM::first!=59246u ||
            source->length()!=2829888 || chunk->length()!=70746u*sizeof(HOM_poly))
            return;
        source->seek(0);
        if (PFLocalHOM::FileCRC(source)!=0x7ed008b7u) return;
        const auto* faces=reinterpret_cast<const HOM_poly*>(chunk->pointer());
        triangles.reserve(11500);
        for (u32 i=59246; i<70746; ++i)
        {
            const auto& p=faces[i];
            Triangle f;
            if (!p.flags && f.init(Convert(p.v1), Convert(p.v2), Convert(p.v3)))
                triangles.push_back(f);
        }
        Msg("* R4 visibility: %u audited faces, MOC %u, PVS %u",
            u32(triangles.size()),u32(UseMask()),u32(UseCell()));
    }

    struct Candidate { const Triangle* face; float score; };
    static Candidate nearby[16];
    static u32 count;

    static void PrepareCell(V origin)
    {
        // Build only the current cell, including directions behind the player.
        // Limiting the number of nearby faces can only keep extra draws.
        cell.clear(origin);
        count=0;
        for (const auto& face:triangles)
        {
            const V delta=origin-face.centre;
            const float distanceSq=delta.dot(delta);
            if (!(distanceSq<64.f*64.f && face.normal.dot(origin-face.v[0])>2.f))
                continue;
            const float score=face.area2/(distanceSq+1.f);
            if (!(score>.003f) || (count==16 && score<=nearby[15].score)) continue;
            u32 place=count<16 ? count++ : 15;
            while (place>0 && nearby[place-1].score<score)
            {
                nearby[place]=nearby[place-1];
                --place;
            }
            nearby[place]={&face,score};
        }
        if (UseCell())
            for (u32 i=0; i<count; ++i)
                cell.add(*nearby[i].face);
        validCell=true;
        validMatrix=false;
    }

    bool Begin()
    {
        if (triangles.empty() || !g_pGameLevel || Device.dwPrecacheFrame ||
            Device.hudViewportData.isRenderActive || Device.hudViewportData.isRenderProcess ||
            Device.hudViewportData.renderZoomRotateFactor!=0.f ||
            ps_r2_ls_flags_ext.test(R2FLAGEXT_WIREFRAME) ||
            !(Device.fViewportNear>0.f && Device.fViewportNear<=.3f))
            return false;
        const u32 current=StaticMask::revision(g_pGameLevel->ObjectSpace.GetStaticModel());
        if (!current) { validCell=validMatrix=false; return false; }
        eye=Convert(Device.vCameraPosition);
        if (!eye.valid()) return false;
        const V origin=Cell::centre(eye);
        if (!validCell || current!=revision || (origin-cell.origin).dot(origin-cell.origin)>0.f)
        {
            revision=current;
            PrepareCell(origin);
        }
        if (!count) return false;
        const Fmatrix& m=Device.mFullTransform;
        if (!validMatrix || memcmp(&matrix,&m,sizeof(Fmatrix)))
        {
            const Row x={{m._11,m._21,m._31},m._41};
            const Row y={{m._12,m._22,m._32},m._42};
            const Row w={{m._14,m._24,m._34},m._44};
            if (!(std::fabs(w.axis.dot(w.axis)-1.f)<.001f &&
                  std::fabs(w.eval(eye))<.002f && std::fabs(x.eval(eye))<.002f &&
                  std::fabs(y.eval(eye))<.002f)) return false;
            mask.clear(x,y,w);
            if (UseMask())
                for (u32 i=0; i<count; ++i)
                    mask.raster(*nearby[i].face);
            matrix=m;
            validMatrix=true;
        }
        return cell.any || mask.any;
    }

    Hit Test(const Fbox& box)
    {
        const V lo=Convert(box.min), hi=Convert(box.max);
        const V centre=(lo+hi)*.5f;
        const V extent=(hi-lo)*.5f+V{.35f,.35f,.35f};
        if (!(extent[0]>=.35f && extent[1]>=.35f && extent[2]>=.35f) ||
            !centre.valid() || !extent.valid()) return Hit::None;
        const float z=mask.w.eval(centre), dz=mask.w.axis.abs().dot(extent);
        const float nearest=z-dz;
        if (!(nearest>15.f)) return Hit::None;
        if (cell.any)
        {
            // An angular sector alone cannot prove that the wall survives near
            // clipping. All rays to the padded box must have forward cosine >
            // .25. The occluder is at least 2-.434 metres from any cell eye.
            const V farthest=(centre-eye).abs()+extent;
            if (nearest*nearest*16.f>farthest.dot(farthest) && cell.hidden(centre,extent))
                return Hit::Cell;
        }
        if (mask.any && mask.hidden(centre,extent,nearest,z+dz))
            return Hit::Mask;
        return Hit::None;
    }

    void Report(u32 cellCount, u32 maskCount)
    {
        if (cellCount && !reportedCell)
        {
            reportedCell=true;
            Msg("* R4 PVS first rejection: %u static draws",cellCount);
        }
        if (maskCount && !reportedMask)
        {
            reportedMask=true;
            Msg("* R4 MOC first rejection: %u static draws",maskCount);
        }
    }
}
