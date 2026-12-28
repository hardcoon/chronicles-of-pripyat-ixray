#pragma once

// COP_ENGINE_PATCH: COP-ENG-334
// One camera, one outdoor sector. Portal and non-camera passes keep their own views.
namespace PFStaticScene
{
    inline bool Enabled()
    {
        static const bool enabled = !strstr(Core.Params, "-pf_no_static_mt");
        return enabled && RImplementation.Sectors.size() == 1;
    }
    bool Submit(dxRender_Visual* root, const CFrustum& view, bool deferred);
    void Reset();
}
