// COP_ENGINE_PATCH: COP-ENG-341
// This is included once, after AnimationKeyCalculate.h in SkeletonAnimated.cpp.
// Only motion interpolation and construction of *local* bone matrices can run
// on workers. Existing callbacks, IK, tracks, hierarchy evaluation, wallmarks,
// visibility updates, random sampling and publication all stay on the caller.
#include "PFBones.h"
#include "../../xrEngine/TaskCpuMode.h"
#include "../../xrEngine/xr_object.h"

extern bool is_render_cubemap;

namespace PFBones
{
    namespace
    {
        constexpr u16 MaxBones = 128;
        constexpr u16 ParallelMinimum = 48;

        struct Key
        {
            const CMotion* motion;
            float time;
            float weight;
            u8 channel;
        };

        // Keep the complex paths (additive effects, >2-way transitions within
        // a channel, physics overrides) on their native implementation.
        struct Bone
        {
            Key input[4];
            u16 count;
            Fmatrix local;
        };

        struct Pose
        {
            Bone bone[MaxBones];
            animation::channel_def channels[2];
            CKinematicsAnimated* owner;
            u16 count;
            u16 accepted;
        };

        // Active only during this particular synchronous CalculateBones call.
        // Neither the graph nor a worker retains the object across frames.
        static thread_local Pose* current = nullptr;

        bool Matches(Bone& bone, CKinematicsAnimated& target, u16 index, bool capture)
        {
            auto& source = target.LL_GetBlendInstance(index);
            xrSRWLockGuard guard(&source.blend_lock, true);
            auto& blends = source.blend_vector();
            const auto size = blends.size();
            if (!size || size > 4 || (!capture && size != bone.count))
                return false;
            u16 n[2] = {};
            for (u16 i = 0; i < size; ++i)
            {
                const auto* b = blends[i];
                if (!b || b->channel > 1 || ++n[b->channel] > 2)
                    return false;
                const CMotion* m = target.LL_GetMotion(b->motionID, index);
                auto& key = bone.input[i];
                if (capture)
                    key = {m, b->timeCurrent, b->blendAmount, b->channel};
                else if (m != key.motion || b->timeCurrent != key.time ||
                         b->blendAmount != key.weight || b->channel != key.channel)
                    return false;
            }
            if (n[0] == 0 || (n[1] && fis_zero(current->channels[1].factor)))
                return false;
            if (capture)
                bone.count = u16(size);
            return true;
        }

        void Sample(Bone& bone, const animation::channel_def* channels)
        {
            CKey keys[2];
            float firstWeight[2];
            u16 n[2] = {};
            for (u16 i = 0; i < bone.count; ++i)
            {
                const auto& input = bone.input[i];
                const u16 channel = input.channel;
                CKey key;
                DequantizeAt(key, input.time, *input.motion);
                if (!n[channel]++)
                {
                    keys[channel] = key;
                    firstWeight[channel] = input.weight;
                }
                else
                {
                    // Same pairwise interpolation as MixInterlerp, including
                    // the zero-total branch and its input order.
                    const float total = firstWeight[channel] + input.weight;
                    const float factor = fis_zero(total) ? 0.f : input.weight / total;
                    KEY_Interp(keys[channel], CKey(keys[channel]), key, clampr(factor, 0.f, 1.f));
                }
            }
            CKey result;
            MixChannels(result, keys, channels, n[1] ? 2 : 1);
            bone.local.mk_xform(result.Q, result.T);
        }

        void Prepare(CKinematicsAnimated& target)
        {
            Pose* pose = current;
            if (!pose || pose->owner != &target || pose->count)
                return;
            const u16 count = target.LL_BoneCount();
            if (count < ParallelMinimum || count > MaxBones || !target.blend_instances || xr_max_concurrency() < 2)
                return;
            target.channels.get_def(0, pose->channels[0]);
            target.channels.get_def(1, pose->channels[1]);
            if (pose->channels[0].rule.extern_ != animation::lerp ||
                pose->channels[1].rule.extern_ != animation::lerp)
                return;
            u16 eligible = 0;
            for (u16 i = 0; i < count; ++i)
            {
                auto& bone = pose->bone[i];
                bone.count = 0;
                if (!target.LL_GetBoneVisible(i) || target.LL_GetBoneInstance(i).callback_overwrite())
                    continue;

                if (Matches(bone, target, i, true))
                    ++eligible;
            }
            if (eligible < ParallelMinimum)
                return;
            // All animation times/weights were copied under their read locks.
            // CMotion tracks are shared immutable OMF data owned by this
            // live instance. The synchronous barrier precedes every callback.
            const u32 lanes = eligible >= 80 ? 4u : 2u;
            xr_parallel_for(0u, lanes, [pose, count, lanes](u32 lane)
            {
                TaskCpuMode::Ensure();
                for (u32 i = count * lane / lanes; i < count * (lane + 1) / lanes; ++i)
                    if (pose->bone[i].count)
                        Sample(pose->bone[i], pose->channels);
            });
            pose->count = count;
        }

        bool Consume(CKinematicsAnimated& target, const CBoneData* data,
                     CBoneInstance& instance, const Fmatrix* parent, u8 mask)
        {
            auto* pose = current;
            if (!pose || pose->owner != &target || mask != u8(-1))
                return false;
            const u16 index = data->GetSelfID();
            if (index >= pose->count || &instance != &target.LL_GetBoneInstance(index))
                return false;
            auto& bone = pose->bone[index];
            if (!bone.count)
                return false;
            // A callback on an earlier bone can change a later blend. Reuse
            // the sample only when the current inputs still agree exactly.
            animation::channel_def second;
            target.channels.get_def(1, second);
            if (second.factor != pose->channels[1].factor ||
                !Matches(bone, target, index, false))
                return false;
            instance.mTransform.mul_43(*parent, bone.local);
            ++pose->accepted;
            return true;
        }

        void Run(CKinematicsAnimated& target)
        {
            // Reuse scratch on the caller. A full pose on the stack would
            // also probe several pages on every already-current skeleton.
            static thread_local Pose pose;
            pose.count = pose.accepted = 0;
            pose.owner = &target;
            struct Scope
            {
                explicit Scope(Pose& p) { current = &p; }
                ~Scope() { current->owner = nullptr; current = nullptr; }
            } scope(pose);
            target.CalculateBones(TRUE);
            static thread_local bool logged = false;
            if (pose.accepted && !logged)
            {
                logged = true;
                Msg("* R4 world bones: %u/%u local matrices used after parallel sampling",
                    u32(pose.accepted), u32(pose.count));
            }
        }
    }

    void CalculateVisible(ISpatial* spatial, IRenderable* renderable, bool zfill)
    {
        auto* visual = renderable->renderable.visual;
        auto* skeleton = static_cast<CKinematics*>(PKinematics(visual));
        if (!skeleton)
            return;
        static const bool enabled = !strstr(Core.Params, "-pf_no_bones_mt");
        auto* animated = PKinematicsAnimated(visual);
        auto* object = animated && !zfill ? spatial->dcast_CObject() : nullptr;
        const bool character = object && g_pGameLevel && !object->getDestroy() &&
            !object->H_Parent() && object->Visual() == visual &&
            object != g_pGameLevel->CurrentViewEntity() &&
            (object->cast_stalker() || object->cast_base_monster()) &&
            !Device.dwPrecacheFrame && !Device.hudViewportData.isRenderProcess &&
            !Device.hudViewportData.isRenderActive &&
            !is_render_cubemap && RImplementation.phase == CRender::PHASE_NORMAL;
        // COP_ENGINE_PATCH: COP-ENG-342
        if (character)
            MarkDistant(*skeleton, object->ID(), spatial->spatial.sphere);
        if (enabled && character && !current)
            Run(*animated);
        else
            skeleton->CalculateBones(TRUE);
        skeleton->CalculateWallmarks();
    }
}
