#pragma once
// COP_ENGINE_PATCH: COP-ENG-340
struct Shader;
class Fvisual;
namespace PFStaticPack
{
    void Reset();
    void Material(Shader* shader);
    void ReadProxies();
    void Vertices(u32 number, ID3DVertexBuffer* vb, const void* src, u32 count, u32 stride);
    // COP_ENGINE_PATCH: COP-ENG-346
    bool Collecting();
    void Request(u32 id, Shader* shader, IReader* chunk);
    void Indices(u32 number, ID3DIndexBuffer* buffer, const u16* src, u32 count);
    void Record(Fvisual* mesh, u32 id);
    void Finish();
    void Join();
    bool Render(R_dsgraph::mapNormalItems& items);
}
