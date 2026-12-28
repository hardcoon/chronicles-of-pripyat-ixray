#pragma once

// COP_ENGINE_PATCH: COP-ENG-343
// COP_ENGINE_PATCH: COP-ENG-344
namespace PFCameraVisibility
{
    enum class Hit { None, Cell, Mask };
    bool Begin();
    Hit Test(const Fbox& box);
    void Report(u32 cellCount, u32 maskCount);
}
