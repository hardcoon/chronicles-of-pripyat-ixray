#pragma once

// COP_ENGINE_PATCH: COP-ENG-337
struct Shader;
namespace PFSunDepth
{
    void BeginLevel();
    void RegisterOpaque(Shader* shader);
    void Apply(u32 cascade, const Fmatrix& projection);
    void Reset();
}
