// COP_ENGINE_PATCH: COP-ENG-342
// Render-only animation LOD. The simulation owns the current bone transforms.
// Only the GPU palette and its previous-frame history may hold for one frame.
#include "PFBones.h"

namespace PFBones
{
    namespace
    {
        struct LodEntry
        {
            const CKinematics* owner;
            u32 frame;
            u16 object;
            float radius2;
            float motion2;
            bool held;
        };

        // Thread-local, bounded, and non-owning. Marks from scene traversal
        // cannot be consumed on another thread or in a subsequent frame.
        LodEntry& Entry(const CKinematics& target)
        {
            static thread_local LodEntry entries[256] = {};
            const auto key = reinterpret_cast<uintptr_t>(&target);
            return entries[((key >> 4) ^ (key >> 12)) & 255];
        }

        bool MainCamera()
        {
            return RImplementation.phase == CRender::PHASE_NORMAL &&
                !Device.hudViewportData.isRenderProcess && !Device.hudViewportData.isRenderActive &&
                Device.hudViewportData.renderZoomRotateFactor == 0.f && Device.fFOV >= 55.f;
        }

        bool Held(const CKinematics& target)
        {
            const auto& entry = Entry(target);
            return entry.owner == &target && entry.frame == Device.dwFrame && entry.held && MainCamera();
        }

        bool UploadHeld(CKinematics& target, u16 count, const ref_constant& now, const ref_constant& old)
        {
            const auto supported = [](const ref_constant& c)
            {
                return c && c->type == RC_float && c->vs.cls == RC_1x4 &&
                    (c->destination & ~u32(RC_dest_vertex_cb_index_mask)) == RC_dest_vertex;
            };
            if (!count || count > target.LL_BoneCount() || !supported(now) || !supported(old))
                return false;
            const u32 bytes = count * 3u * u32(sizeof(Fvector4));
            void* output = nullptr;
            void* previous = nullptr;
            RCache.get_ConstantDirect(s_bones_array_const, bytes, &output, nullptr, nullptr);
            RCache.get_ConstantDirect(s_bones_array_const_old, bytes, &previous, nullptr, nullptr);
            if (!output || !previous)
                return false;
            auto* row = static_cast<Fvector4*>(output);
            for (u16 i = 0; i < count; ++i)
            {
                const auto& m = target.LL_GetTransform_R_old(i);
                row[0].set(m._11, m._21, m._31, m._41);
                row[1].set(m._12, m._22, m._32, m._42);
                row[2].set(m._13, m._23, m._33, m._43);
                row += 3;
            }
            // Same character-space pose for current and previous palettes.
            // World motion and camera motion are still evaluated every frame.
            if (previous != output)
                memmove(previous, output, bytes);
            return true;
        }
    }

    void Forget(CKinematics& target)
    {
        auto& entry = Entry(target);
        if (entry.owner == &target)
            entry = {};
    }

    void MarkDistant(CKinematics& target, u16 id, const Fsphere& sphere)
    {
        static const bool enabled = !strstr(Core.Params, "-pf_no_anim_lod");
        if (!enabled || !MainCamera() || !Device.dwFrame || !Device.dwTimeDelta ||
            Device.dwTimeDelta > 25 || id == u16(-1) || !(sphere.R > 0.f))
            return;
        Fvector direction;
        direction.sub(sphere.P, Device.vCameraPosition);
        const float depth = Device.vCameraDirection.dotproduct(direction) - sphere.R;
        if (!(depth >= 90.f))
            return;
        const float scale = 0.5f * RCache.get_target_height() * _abs(Device.mProject._22) / depth;
        if (!(scale > 0.f && scale * (2.f * sphere.R) <= 40.f))
            return;
        auto& entry = Entry(target);
        if (entry.frame == Device.dwFrame)
            return; // A duplicate sector visit or a hash collision cannot replace a live slot.
        const bool consecutive = entry.owner == &target && entry.object == id &&
            entry.frame + 1 == Device.dwFrame && target.dwFirstRenderFrame == entry.frame;
        const bool skip = consecutive && !entry.held && ((Device.dwFrame + id) & 1);
        // Translation and rotation are both limited. Estimate deformation in
        // pixels using a radius of two bounding spheres around the local origin.
        const float limit2 = skip ? 0.5f * _sqr(1.5f / scale) : 0.f;
        entry = {&target, Device.dwFrame, id, _sqr(2.f * sphere.R), limit2, false};
    }

    bool MayHold(CKinematics& target)
    {
        const auto& entry = Entry(target);
        return entry.owner == &target && entry.frame == Device.dwFrame && entry.motion2 > 0.f &&
            target.dwFirstRenderFrame + 1 == Device.dwFrame && MainCamera();
    }

    bool TryHold(CKinematics& target)
    {
        auto& entry = Entry(target);
        const u16 count = target.LL_BoneCount();
        for (u16 i = 0; i < count; ++i)
        {
            auto& bone = target.LL_GetBoneInstance(i);
            if (bone.callback_overwrite())
                return false;
            const auto& a = bone.mRenderTransform;
            const auto& b = bone.mRenderTransform_tmp;
            const float basis2 = a.i.distance_to_sqr(b.i) + a.j.distance_to_sqr(b.j) + a.k.distance_to_sqr(b.k);
            if (!(a.c.distance_to_sqr(b.c) + entry.radius2 * basis2 <= entry.motion2))
                return false;
        }
        entry.held = true;
        static thread_local bool logged = false;
        if (!logged)
        {
            logged = true;
            Msg("* R4 animation LOD: reused distant NPC render pose, %u bones", u32(count));
        }
        return true;
    }
}
