#pragma once

class CKinematics;
class ISpatial;
class IRenderable;

namespace PFBones
{
    // COP_ENGINE_PATCH: COP-ENG-341
    void CalculateVisible(ISpatial* spatial, IRenderable* renderable, bool zfill);

    // COP_ENGINE_PATCH: COP-ENG-342
    void Forget(CKinematics& target);
    void MarkDistant(CKinematics& target, u16 id, const Fsphere& sphere);
    bool MayHold(CKinematics& target);
    bool TryHold(CKinematics& target);
}
