#pragma once

// COP_ENGINE_PATCH: COP-ENG-336 - R4 private, render thread only.
struct Shader;
namespace PFHiZ
{
    void RegisterOpaque(Shader* shader);
    void Initialize();
    void Filter();
    void Reset(bool clearLevel);
}
