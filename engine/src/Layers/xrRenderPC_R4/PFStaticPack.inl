// COP_ENGINE_PATCH: COP-ENG-340
#include "../xrRenderDX10/dx10BufferUtils.h"
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <cmath>
#include <array>
#include <future>

namespace PFStaticPack
{
namespace
{
    // All pointers in the snapshot are identity keys. Only Publish and Render
    // dereference engine objects. No ordering assumptions about the draw list.
    // COP_ENGINE_PATCH: COP-ENG-345. Offline simplification preserves the
    // original vertex stream, material, lightmap and all locked borders.
    struct Proxy
    {
        u32 vb, base, n, ib, start, count, vcrc, icrc;
        ID3DVertexBuffer* verified = nullptr;
        std::vector<u16> data;
    };
    using Proxies = std::unordered_map<u32,Proxy>;
    std::unordered_multimap<u32,u32> ranges;
    bool proxyReported = false;
    u32 Checksum(const void* data,size_t n)
    {
        static const auto table = [] {
            std::array<u32,256> result{};
            for (u32 j=0;j<256;++j)
            {
                u32 v=j;
                for (u32 i=0;i<8;++i) v=(v>>1)^((v&1u)?0xedb88320u:0u);
                result[j]=v;
            }
            return result;
        }();
        u32 crc=~0u;
        auto* p=static_cast<const u8*>(data);
        for (size_t j=0;j<n;++j) crc=(crc>>8)^table[(crc^p[j])&255];
        return ~crc;
    }

    struct Leaf
    {
        Shader* shader;
        const void* geometry;
        ID3DIndexBuffer* ib;
        Fvisual* mesh;
        int x, z;
        u32 base, count, first, size, id;
        Fvector center;
        float radius;
        bool proxy;
    };
    struct Input
    {
        std::unordered_map<ID3DIndexBuffer*,std::vector<u16>> indices;
        Proxies proxies;
        std::vector<Leaf> leaves;
        size_t bytes = 0;
    };
    struct Group
    {
        u32 base, span, first, tris, vertices, mask;
        u32 stamp = 0, seen = 0;
        bool skip = false;
        u32 farFirst=0, farTris=0;
        Fvector center{};
        float threshold2=0;
    };
    struct Result
    {
        std::vector<u16> data;
        std::vector<Group> groups;
        std::vector<std::pair<Fvisual*,u32>> slots;
    };
    // COP_ENGINE_PATCH: COP-ENG-346
    // Loader-only metadata. Hold just the referenced spans of the primary
    // index buffers and check the actual Fvisual binding before publication.
    struct RequestRange { u32 id, base, n, first, count; };
    struct Captured { ID3DIndexBuffer* ib; RequestRange range; u32 offset; };
    std::unordered_map<u32,std::vector<RequestRange>> requests;
    std::unordered_map<u32,Captured> captured;

    std::future<Result> pending;
    Input input;
    std::unordered_set<Shader*> opaque;
    std::vector<Group> groups;
    ID3DIndexBuffer* packed = nullptr;
    u32 serial = 0;
    bool enabled = false, reported = false;

    bool Plain(ShaderElement* e)
    {
        if (!e || e->passes.size() != 1 || e->flags.bLandscape || e->flags.bScopeMask ||
            e->flags.bDistort || e->flags.bEmissive || e->flags.bWmark ||
            e->flags.bStrictB2F || e->flags.iPriority / 2 || !e->passes[0]._get())
            return false;
        const SPass& p = *e->passes[0];
        return p.vs._get() && p.ps._get() && *p.vs->cName && *p.ps->cName &&
            !strncmp(*p.vs->cName, "deffer_base", 11) && !strncmp(*p.ps->cName, "deffer_base", 11) &&
            (!p.gs._get() || !p.gs->gs) && (!p.hs._get() || !p.hs->sh) && (!p.ds._get() || !p.ds->sh);
    }

    Result Prepare(Input source)
    {
        Result r;
        auto& list = source.leaves;
        const auto key = [](const Leaf& a) {
            return std::make_tuple(uintptr_t(a.geometry),uintptr_t(a.shader),a.x,a.z);
        };
        std::sort(list.begin(),list.end(),[&](const Leaf& a,const Leaf& b) {
            return key(a) == key(b) ? a.base < b.base : key(a) < key(b);
        });
        const auto& indices = source.indices;
        for (size_t i = 0; i < list.size();)
        {
            const Leaf& a = list[i];
            size_t end = i + 1;
            u32 hi = a.base + a.count;
            while (end < list.size() && end-i < 4 && key(list[end]) == key(a) &&
                list[end].base + list[end].count - a.base <= 65535)
            {
                hi = (std::max)(hi, list[end].base + list[end].count);
                ++end;
            }
            if (end-i == 1 && !a.proxy) { ++i; continue; }
            Group g{a.base,hi-a.base,u32(r.data.size()),0,0,(1u << (end-i))-1};
            bool valid = true;
            for (size_t k=i;k<end && valid;++k)
            {
                const Leaf& l = list[k];
                const auto it = indices.find(l.ib);
                if (it == indices.end() || size_t(l.first)+l.size > it->second.size() ||
                    r.data.size()+l.size > 48u*1024*1024) { valid = false; break; }
                const u16* src = it->second.data()+l.first;
                for (u32 j=0;j<l.size;++j)
                {
                    if (src[j] >= l.count) { valid = false; break; }
                    r.data.push_back(u16(src[j] + (l.base - a.base)));
                }
                g.tris += l.size/3;
                g.vertices += l.count;
            }
            if (valid)
            {
                // Build one far representation per complete material cluster.
                // Keep the full-detail sections of a mixed cluster intact.
                g.center=a.center;
                float radius=0.f;
                bool reduced=false;
                g.farFirst=u32(r.data.size());
                for (size_t k=i;k<end;++k) reduced |= list[k].proxy;
                if (reduced && r.data.size()+size_t(g.tris)*3 <= 48u*1024*1024)
                {
                    for (size_t k=i;k<end;++k)
                    {
                        const Leaf& l=list[k];
                        radius=(std::max)(radius,l.radius+g.center.distance_to(l.center));
                        const u16* src=indices.at(l.ib).data()+l.first;
                        u32 n=l.size;
                        if (l.proxy)
                        {
                            const auto& proxy=source.proxies.at(l.id);
                            if (Checksum(src,size_t(l.size)*2)==proxy.icrc)
                            {
                                src=proxy.data.data();
                                n=u32(proxy.data.size());
                            }
                        }
                        for (u32 j=0;j<n;++j) r.data.push_back(u16(src[j]+(l.base-g.base)));
                    }
                    g.farTris=(u32(r.data.size())-g.farFirst)/3;
                    g.threshold2=(260.f+radius)*(260.f+radius);
                    if (g.farTris>=g.tris) { g.farTris=0; r.data.resize(g.farFirst); }
                }
                if (!g.farTris && g.mask==1) { r.data.resize(g.first); i=end; continue; }
                r.groups.push_back(g);
                for (size_t k=i;k<end;++k)
                    r.slots.emplace_back(list[k].mesh,(u32(r.groups.size()) << 3) | u32(k-i));
            }
            else r.data.resize(g.first);
            i=end;
        }
        return r;
    }

    void Publish(Result r)
    {
        if (r.data.empty()) return;
        ID3DIndexBuffer* buffer = nullptr;
        if (FAILED(dx10BufferUtils::CreateIndexBuffer(&buffer,r.data.data(),UINT(r.data.size()*2))) || !buffer)
        {
            _RELEASE(buffer);
            return;
        }
        packed = buffer;
        groups.swap(r.groups);
        for (const auto& pair : r.slots) pair.first->pfStaticPack = pair.second;
        Msg("* R4 static batches: %u groups, %u leaves, %u KiB",u32(groups.size()),u32(r.slots.size()),u32(r.data.size()/512));
    }

    u32 Slot(dxRender_Visual* v)
    {
        return v->Type == MT_NORMAL ? static_cast<Fvisual*>(v)->pfStaticPack : 0;
    }
}

void Reset()
{
    if (pending.valid()) { pending.wait(); pending = std::future<Result>{}; }
    enabled = !strstr(Core.Params,"-pf_no_static_batch");
    input = Input{};
    opaque.clear();
    requests.clear();
    captured.clear();
    groups.clear();
    ranges.clear();
    proxyReported=false;
    serial = 0;
    reported = false;
    _RELEASE(packed);
}

void ReadProxies()
{
    if (!enabled || strstr(Core.Params,"-pf_no_hlod") || !FS.exist("$level$","level.pfhlod")) return;
    IReader* reader=FS.r_open("$level$","level.pfhlod");
    if (!reader) return;
    // Reject unknown companion revisions before parsing offsets.
    if (reader->length()==20974624 && reader->r_u32()==0x31444c48u &&
        reader->r_u32()==8494 && reader->r_u32()==0x08b83835u &&
        Checksum(reader->pointer(),reader->length()-12)==0x08b83835u)
    {
        for (u32 i=0;i<8494;++i)
        {
            if (reader->elapsed()<40) break;
            const u32 id=reader->r_u32();
            Proxy p{};
            p.vb=reader->r_u32(); p.base=reader->r_u32(); p.n=reader->r_u32(); p.ib=reader->r_u32();
            p.start=reader->r_u32(); p.count=reader->r_u32();
            p.vcrc=reader->r_u32(); p.icrc=reader->r_u32();
            const u32 n=reader->r_u32();
            if (!n || n%3 || n>=p.count || n>u32(reader->elapsed())/2) break;
            p.data.resize(n);
            reader->r(p.data.data(),n*2);
            if (*std::max_element(p.data.begin(),p.data.end())>=p.n) break;
            ranges.emplace(p.vb,id);
            input.proxies.emplace(id,std::move(p));
        }
        if (input.proxies.size()!=8494 || reader->elapsed()!=0)
        {
            ranges.clear();
            input.proxies.clear();
        }
    }
    FS.r_close(reader);
}

void Vertices(u32 number, ID3DVertexBuffer* vb, const void* src, u32 count, u32 stride)
{
    if (ranges.empty() || !vb || !src || stride!=32) return;
    const auto range=ranges.equal_range(number);
    for (auto it=range.first;it!=range.second;++it)
    {
        auto& p=input.proxies.at(it->second);
        if (size_t(p.base)+p.n<=count &&
            Checksum(static_cast<const u8*>(src)+size_t(p.base)*stride,size_t(p.n)*stride)==p.vcrc)
            p.verified=vb;
    }
}

void Material(Shader* shader)
{
    if (enabled && shader && Plain(shader->E[0]._get()) && Plain(shader->E[1]._get()) &&
        (!shader->E[4]._get() || !shader->E[4]->flags.bDistort)) opaque.insert(shader);
}

bool Collecting()
{
    return enabled && !opaque.empty();
}

void Request(u32 id, Shader* shader, IReader* chunk)
{
    if (!opaque.count(shader) || chunk->elapsed() < 24) return;
    const auto position = chunk->tell();
    chunk->advance(4); // VB identity is already enforced by rm_geom and the HLOD vertex CRC.
    const u32 base=chunk->r_u32(), n=chunk->r_u32(), ib=chunk->r_u32();
    const u32 first=chunk->r_u32(), count=chunk->r_u32();
    chunk->seek(position);
    if (n && n<=65535 && count && !(count%3))
        requests[ib].push_back({id,base,n,first,count});
}

void Indices(u32 number,ID3DIndexBuffer* buffer,const u16* src,u32 count)
{
    if (!enabled || !buffer || !src || !count) return;
    const auto found=requests.find(number);
    if (found==requests.end()) return;
    const size_t budget=(256u*1024*1024-input.bytes)/sizeof(u16);
    size_t total=0;
    for (const auto& range : found->second)
        if (range.first<=count && range.count<=count-range.first && range.count<=budget-total)
            total+=range.count;
    if (!total) { requests.erase(found); return; }
    auto& compact=input.indices[buffer];
    compact.resize(total);
    u32 pos=0;
    for (const auto& range : found->second)
    {
        if (range.first>count || range.count>count-range.first || range.count>budget-pos) continue;
        memcpy(compact.data()+pos,src+range.first,size_t(range.count)*sizeof(u16));
        captured.emplace(range.id,Captured{buffer,range,pos});
        pos+=range.count;
    }
    input.bytes+=total*sizeof(u16);
    requests.erase(found);
}

void Record(Fvisual* m,u32 id)
{
    if (!enabled || m->hasStaticMask() || !opaque.count(m->shader._get()) ||
        !m->p_rm_Vertices || !m->p_rm_Indices || !m->rm_geom._get() ||
        !m->vCount || m->vCount > 65535 || !m->iCount || m->iCount%3 ||
        m->iCount/3 != m->dwPrimitives || m->vBase + m->vCount < m->vBase) return;
    const auto capture=captured.find(id);
    if (capture==captured.end()) return;
    const auto& c=capture->second;
    if (c.ib!=m->p_rm_Indices || c.range.first!=m->iBase || c.range.count!=m->iCount ||
        c.range.base!=m->vBase || c.range.n!=m->vCount) return;
    const auto& p = m->vis.sphere.P;
    const auto it=input.proxies.find(id);
    const bool reduced=it!=input.proxies.end() && it->second.verified==m->p_rm_Vertices &&
        it->second.base==m->vBase && it->second.n==m->vCount &&
        it->second.start==m->iBase && it->second.count==m->iCount;
    input.leaves.push_back({m->shader._get(),m->rm_geom._get(),m->p_rm_Indices,m,
        int(floorf(p.x/64.f)),int(floorf(p.z/64.f)),m->vBase,m->vCount,c.offset,m->iCount,id,p,m->vis.sphere.R,reduced});
}

void Finish()
{
    opaque.clear();
    ranges.clear();
    requests.clear();
    captured.clear();
    if (input.bytes) Msg("* R4 static batches: compact source %u KiB",u32(input.bytes/1024));
    if (input.leaves.empty()) { input=Input{}; return; }
    // Private CPU work can overlap details, HOM, lights and sector loading.
    // The loader alone owns D3D, the file system, and the level's visuals.
    if (!strstr(Core.Params,"-pf_no_resource_mt"))
    {
        try
        {
            auto snapshot=std::make_shared<Input>(std::move(input));
            try
            {
                pending=std::async(std::launch::async,[snapshot]() { return Prepare(std::move(*snapshot)); });
                Msg("* R4 static batches: asynchronous preparation");
                return;
            }
            catch (const std::system_error&) { input=std::move(*snapshot); }
        }
        catch (const std::bad_alloc&) { input=Input{}; return; }
    }
    try { Publish(Prepare(std::move(input))); }
    catch (const std::bad_alloc&) { Msg("! R4 static batches: using original ranges"); }
    input=Input{};
}

void Join()
{
    if (!pending.valid()) return;
    try { Publish(pending.get()); }
    catch (const std::exception&) { Msg("! R4 static batches: worker failed, using original ranges"); }
}

bool Render(R_dsgraph::mapNormalItems& items)
{
    // No batching with a per-draw LOD constant, even if it happens to be equal.
    if (!packed || items.empty() || RCache.LOD.c_LOD) return false;
    if (!++serial)
    {
        for (auto& g : groups) g.stamp = 0;
        ++serial;
    }
    bool ready = false;
    for (const auto& item : items)
    {
        const u32 slot = Slot(item.pVisual);
        if (!slot) continue;
        Group& g = groups[(slot >> 3)-1];
        if (g.stamp != serial) { g.stamp=serial; g.seen=0; g.skip=false; }
        const u32 bit = 1u << (slot & 7);
        if (g.seen & bit) g.skip = true;
        g.seen |= bit;
        ready |= g.seen == g.mask;
    }
    if (!ready) return false;
    for (auto& item : items)
    {
        const u32 slot = Slot(item.pVisual);
        if (slot)
        {
            Group& g = groups[(slot >> 3)-1];
            if (!g.skip && g.seen == g.mask)
            {
                if ((slot & 7) == 0)
                {
                    auto* v = static_cast<Fvisual*>(item.pVisual);
                    // Bind the packed IB once, without bouncing through the original IB.
                    auto* geometry = v->rm_geom._get();
                    RCache.set_Format(&*geometry->dcl);
                    RCache.set_Vertices(geometry->vb, geometry->vb_stride);
                    RCache.set_Indices(packed);
                    const bool farMesh=g.farTris && Device.fFOV>=55.f &&
                        !Device.hudViewportData.isRenderActive && !Device.hudViewportData.isRenderProcess &&
                        Device.hudViewportData.renderZoomRotateFactor==0.f &&
                        Device.vCameraPosition.distance_to_sqr(g.center)>g.threshold2;
                    RCache.Render(D3DPT_TRIANGLELIST,g.base,0,g.span,
                        farMesh?g.farFirst:g.first,farMesh?g.farTris:g.tris);
                    if (farMesh && !proxyReported)
                    {
                        Msg("* R4 building HLOD: first range %u -> %u",g.tris,g.farTris);
                        proxyReported=true;
                    }
                    RCache.stat.r.s_static.add(g.vertices);
                    if (!reported && g.mask>1) { Msg("* R4 static batches: first complete group"); reported=true; }
                }
                continue;
            }
        }
        const float lod = calcLOD(item.ssa,item.pVisual->vis.sphere.R);
        RCache.LOD.set_LOD(lod);
        item.pVisual->Render(lod);
    }
    return true;
}
}
