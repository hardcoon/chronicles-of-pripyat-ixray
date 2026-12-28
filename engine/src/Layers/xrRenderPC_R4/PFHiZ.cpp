#include "stdafx.h"
#include "PFHiZ.h"
#include "../xrRender/FBasicVisual.h"
#include "../../xrCore/Collision/StaticMask.h"
#include "../../xrEngine/IGame_Persistent.h"
#include "../../xrEngine/Environment.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <wrl/client.h>

// COP_ENGINE_PATCH: COP-ENG-336
// Capture only immutable, opaque level surfaces. The scene DSV also contains
// moving objects, alpha-tested vegetation and occasionally the HUD, so it
// cannot prove occlusion on any subsequent frame.
namespace PFHiZ
{
namespace Detail
{
using Microsoft::WRL::ComPtr;
using Visual = dxRender_Visual;
constexpr u32 Tile = 8;
constexpr u32 Warmup = 10;
constexpr size_t MaxAnchors = 64;
constexpr size_t MaxPhases = 16;

struct View
{
    Fmatrix full, view, projection;
    Fvector position;
    IGame_Level* level;
    CSector* sector;
    u32 revision, width, height;

    bool same(const View& v) const
    {
        return level == v.level && sector == v.sector && revision == v.revision &&
            width == v.width && height == v.height &&
            !memcmp(&position, &v.position, sizeof(position)) &&
            !memcmp(&view, &v.view, sizeof(view)) &&
            !memcmp(&projection, &v.projection, sizeof(projection)) &&
            !memcmp(&full, &v.full, sizeof(full));
    }
};

struct Jitter
{
    float x, y;
    bool operator==(const Jitter& j) const { return x == j.x && y == j.y; }
};

struct Anchor
{
    Visual* visual;
    ShaderElement* element;
    float score;
    bool operator==(const Anchor& a) const { return visual == a.visual && element == a.element; }
};

struct Phase
{
    Jitter jitter;
    std::unordered_map<Visual*, ShaderElement*> hidden;
};

struct Mip
{
    u32 w, h;
    std::vector<float> z;
    float at(u32 x, u32 y) const { return z[y * w + x]; }
};

struct GPU
{
    ComPtr<ID3D11ComputeShader> reduce;
    ComPtr<ID3D11DepthStencilView> depth;
    ComPtr<ID3D11ShaderResourceView> source;
    ComPtr<ID3D11Texture2D> tiles, staging;
    ComPtr<ID3D11UnorderedAccessView> dest;
    u32 width = 0, height = 0;
};

static GPU gpu;
static std::unordered_set<Shader*> opaque;
static std::vector<Anchor> anchors, scratch;
static std::vector<Mip> pyramid;
static std::vector<Phase> phases;
static View view;
static Jitter pendingJitter;
static u32 lastFrame = 0, steady = 0;
static bool pending = false, stale = false, failed = false;
static bool reportedStatus = false, reportedReadback = false, reportedReject = false, reportedFailure = false;

static void Invalidate()
{
    steady = 0;
    stale = true;
    phases.clear();
    anchors.clear();
}

static bool Enabled()
{
    static const bool enabled = !strstr(Core.Params, "-pf_no_hiz");
    return enabled;
}

static void Fail(HRESULT hr)
{
    if (!reportedFailure)
    {
        Msg("! [PF HiZ] unavailable (0x%08x), preserving all draws", unsigned(hr));
        reportedFailure = true;
    }
    failed = true;
    Invalidate();
    pending = false;
    gpu = GPU{};
}

// A clear pixel, an incomplete tile and an invalid depth all become far.
// D24 uses forward Z. No filtering, interpolation or multisample resolve.
static constexpr char ReduceShader[] = R"(
Texture2D<float> inputZ : register(t0);
RWTexture2D<float> outputZ : register(u0);
[numthreads(8,8,1)]
void main(uint3 id : SV_DispatchThreadID)
{
    uint w, h;
    inputZ.GetDimensions(w, h);
    uint2 base = id.xy * 8;
    if (base.x >= w || base.y >= h) return;
    float z = 0;
    [unroll] for (uint y = 0; y < 8; ++y)
    [unroll] for (uint x = 0; x < 8; ++x)
    {
        float d = inputZ.Load(int3(base + uint2(x, y), 0));
        z = max(z, (d > 0 && d <= 1) ? d : 1);
    }
    outputZ[id.xy] = z;
}
)";

static HRESULT CreateResources(ID3D11Device* device, u32 w, u32 h)
{
    GPU next;
    next.reduce = gpu.reduce;
    if (!next.reduce)
    {
        ComPtr<ID3DBlob> code;
        HRESULT hr = D3DCompile(ReduceShader, sizeof(ReduceShader) - 1, "PFHiZ", nullptr, nullptr,
            "main", "cs_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, code.GetAddressOf(), nullptr);
        if (FAILED(hr)) return hr;
        hr = device->CreateComputeShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr,
            next.reduce.GetAddressOf());
        if (FAILED(hr)) return hr;
    }
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width = next.width = w;
    desc.Height = next.height = h;
    desc.ArraySize = desc.MipLevels = desc.SampleDesc.Count = 1;
    desc.Format = DXGI_FORMAT_R24G8_TYPELESS;
    desc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
    ComPtr<ID3D11Texture2D> depth;
    HRESULT hr = device->CreateTexture2D(&desc, nullptr, depth.GetAddressOf());
    if (FAILED(hr)) return hr;
    D3D11_DEPTH_STENCIL_VIEW_DESC dsv{};
    dsv.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    dsv.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    hr = device->CreateDepthStencilView(depth.Get(), &dsv, next.depth.GetAddressOf());
    if (FAILED(hr)) return hr;
    D3D11_SHADER_RESOURCE_VIEW_DESC srv{};
    srv.Format = DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
    srv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srv.Texture2D.MipLevels = 1;
    hr = device->CreateShaderResourceView(depth.Get(), &srv, next.source.GetAddressOf());
    if (FAILED(hr)) return hr;

    desc.Width = (w + Tile - 1) / Tile;
    desc.Height = (h + Tile - 1) / Tile;
    desc.Format = DXGI_FORMAT_R32_FLOAT;
    desc.BindFlags = D3D11_BIND_UNORDERED_ACCESS;
    hr = device->CreateTexture2D(&desc, nullptr, next.tiles.GetAddressOf());
    if (FAILED(hr)) return hr;
    hr = device->CreateUnorderedAccessView(next.tiles.Get(), nullptr, next.dest.GetAddressOf());
    if (FAILED(hr)) return hr;
    desc.BindFlags = 0;
    desc.Usage = D3D11_USAGE_STAGING;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    hr = device->CreateTexture2D(&desc, nullptr, next.staging.GetAddressOf());
    if (FAILED(hr)) return hr;

    pyramid.clear();
    for (u32 x = desc.Width, y = desc.Height;; x = (x + 1) / 2, y = (y + 1) / 2)
    {
        pyramid.push_back({x, y, std::vector<float>(x * y)});
        if (x == 1 && y == 1) break;
    }
    gpu = std::move(next);
    return S_OK;
}

static void Capture(ID3D11DeviceContext* ctx, Jitter jitter)
{
    // Keep the native draw queue and render order intact. All draw state goes
    // through the normal backend, including the static surface masks.
    ID3D11RenderTargetView* saved[D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT];
    auto* zb = RCache.get_ZB();
    for (u32 i = 0; i < D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT; ++i)
    {
        saved[i] = RCache.get_RT(i);
        RCache.set_RT(nullptr, i);
    }
    RCache.set_ZB(gpu.depth.Get());
    ctx->ClearDepthStencilView(gpu.depth.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);
    RCache.set_xform_world(Fidentity);
    for (const Anchor& a : anchors)
    {
        RCache.set_Element(a.element);
        RImplementation.apply_lmaterial();
        RCache.LOD.set_LOD(1.f);
        a.visual->Render(1.f);
    }
    RCache.set_ZB(zb);
    for (u32 i = 0; i < D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT; ++i)
        RCache.set_RT(saved[i], i);

    // RCache defers OM binding until its next draw. Ensure the private DSV
    // is unbound here even if no state transition flushed the OM yet.
    ctx->OMSetRenderTargets(0, nullptr, nullptr);
    ComPtr<ID3D11ComputeShader> cs;
    ComPtr<ID3D11ShaderResourceView> srv;
    ComPtr<ID3D11UnorderedAccessView> uav;
    ctx->CSGetShader(cs.GetAddressOf(), nullptr, nullptr);
    ctx->CSGetShaderResources(0, 1, srv.GetAddressOf());
    ctx->CSGetUnorderedAccessViews(0, 1, uav.GetAddressOf());
    ctx->CSSetShader(gpu.reduce.Get(), nullptr, 0);
    ctx->CSSetShaderResources(0, 1, gpu.source.GetAddressOf());
    ctx->CSSetUnorderedAccessViews(0, 1, gpu.dest.GetAddressOf(), nullptr);
    ctx->Dispatch((pyramid[0].w + 7) / 8, (pyramid[0].h + 7) / 8, 1);
    ctx->CSSetUnorderedAccessViews(0, 1, uav.GetAddressOf(), nullptr);
    ctx->CSSetShaderResources(0, 1, srv.GetAddressOf());
    ctx->CSSetShader(cs.Get(), nullptr, 0);
    ctx->CopyResource(gpu.staging.Get(), gpu.tiles.Get());
    pendingJitter = jitter;
    stale = false;
    pending = true;
}

static bool ReadDepth(ID3D11DeviceContext* ctx)
{
    D3D11_MAPPED_SUBRESOURCE mapped{};
    const HRESULT hr = ctx->Map(gpu.staging.Get(), 0, D3D11_MAP_READ, D3D11_MAP_FLAG_DO_NOT_WAIT, &mapped);
    if (hr == DXGI_ERROR_WAS_STILL_DRAWING) return false;
    if (FAILED(hr)) { Fail(hr); return false; }
    pending = false;
    Mip& base = pyramid.front();
    const bool valid = !stale && mapped.pData && mapped.RowPitch >= base.w * sizeof(float);
    if (valid)
    {
        for (u32 y = 0; y < base.h; ++y)
            memcpy(base.z.data() + base.w * y, static_cast<const u8*>(mapped.pData) + mapped.RowPitch * y,
                base.w * sizeof(float));
    }
    ctx->Unmap(gpu.staging.Get(), 0);
    if (!valid) return false;
    for (float& sample : base.z)
        if (!(sample > 0 && sample <= 1)) sample = 1.f;
    for (size_t i = 1; i < pyramid.size(); ++i)
    {
        const Mip& src = pyramid[i - 1];
        Mip& dst = pyramid[i];
        for (u32 y = 0; y < dst.h; ++y)
        for (u32 x = 0; x < dst.w; ++x)
        {
            const u32 a = 2 * x, b = 2 * y;
            const u32 c = std::min(a + 1, src.w - 1), d = std::min(b + 1, src.h - 1);
            dst.z[y * dst.w + x] = std::max(std::max(src.at(a, b), src.at(a, d)),
                std::max(src.at(c, b), src.at(c, d)));
        }
    }
    return true;
}

// Prove that the *entire* padded box is behind every overlapping cell.
// Crossing the near or far plane, touching the viewport edge, invalid
// coordinates or even one uncovered sample keeps the original draw.
static bool Hidden(const Fbox& bounds, Jitter jitter)
{
    if (!(bounds.min.x <= bounds.max.x && bounds.min.y <= bounds.max.y && bounds.min.z <= bounds.max.z))
        return false;
    float x0 = float(view.width), x1 = 0, y0 = float(view.height), y1 = 0, nearest = 1.f;
    for (u32 i = 0; i != 8; ++i)
    {
        Fvector point;
        point.set((i & 1) ? bounds.max.x + .1f : bounds.min.x - .1f,
                  (i & 2) ? bounds.max.y + .1f : bounds.min.y - .1f,
                  (i & 4) ? bounds.max.z + .1f : bounds.min.z - .1f);
        Fvector4 clip;
        view.full.transform(clip, point);
        if (!(clip.w > 15.f && clip.z > 0.f && clip.z < clip.w)) return false;
        const float x = (.5f + .5f * (clip.x / clip.w + jitter.x)) * view.width;
        const float y = (.5f - .5f * (clip.y / clip.w + jitter.y)) * view.height;
        if (!(x > 3 && x < view.width - 3 && y > 3 && y < view.height - 3)) return false;
        x0 = std::min(x0, x - 3);
        x1 = std::max(x1, x + 3);
        y0 = std::min(y0, y - 3);
        y1 = std::max(y1, y + 3);
        nearest = std::min(nearest, clip.z / clip.w);
    }
    u32 left = u32(x0) / Tile, right = u32(x1) / Tile;
    u32 top = u32(y0) / Tile, bottom = u32(y1) / Tile;
    size_t i = 0;
    while (i + 1 < pyramid.size() && (right - left > 3 || bottom - top > 3))
    {
        ++i;
        left >>= 1; right >>= 1;
        top >>= 1; bottom >>= 1;
    }
    const Mip& mip = pyramid[i];
    if (bottom >= mip.h || right >= mip.w) return false;
    for (u32 y = top; y <= bottom; ++y)
    for (u32 x = left; x <= right; ++x)
    {
        const float farthest = mip.at(x, y);
        if (!(farthest > 0 && nearest > farthest + .00005f)) return false;
    }
    return true;
}

static bool BaseName(LPCSTR name)
{
    return name && !strncmp(name, "deffer_base", 11) && (!name[11] || name[11] == '_');
}

// Visit only the primary, opaque static queue. Check the actual pass keys,
// not just the level material name. Never include a tessellated variant.
template<class Visitor>
static void Visit(Visitor visitor)
{
    for (auto& vs : RImplementation.mapNormalPasses[0][0])
    {
        if (!vs.key || !BaseName(*vs.key->cName)) continue;
        for (auto& gs : vs.val)
        for (auto& ps : gs.val)
        {
            if (gs.key || ps.val.hs || ps.val.ds || !ps.key) continue;
            for (auto& ct : ps.val.mapCS)
            for (auto& st : ct.val)
            for (auto& tx : st.val)
            {
                if (tx.val.empty()) continue;
                visitor(tx.val, [&](Visual* v, float distSq) -> ShaderElement*
                {
                    if (v->Type != MT_NORMAL || !opaque.count(v->shader._get())) return nullptr;
                    auto* e = RImplementation.rimp_select_sh_static(v, distSq + EPS);
                    if (!e || e->passes.size() != 1 || e->flags.bLandscape || e->flags.bScopeMask ||
                        e->flags.bDistort || e->flags.bEmissive || e->flags.bWmark || e->flags.bStrictB2F)
                        return nullptr;
                    const SPass& p = *e->passes[0];
                    if (p.vs._get() != vs.key || p.ps->ps != ps.key || !BaseName(*p.ps->cName) ||
                        p.state->state != st.key || p.T._get() != tx.key || p.constants._get() != ct.key)
                        return nullptr;
                    return e;
                });
            }
        }
    }
}

static bool Near(float radius, float distSq)
{
    return radius >= 2.f && distSq >= 0.f && distSq < (radius + 45.f) * (radius + 45.f);
}

// Revalidate every occluder in the submitted graph before accepting a
// delayed result. A hidden or reclassified mesh revokes the whole proof.
static void SelectAnchors()
{
    scratch.clear();
    Visit([](auto& items, auto element)
    {
        for (const auto& item : items)
        {
            Visual* v = item.pVisual;
            if (v->Type != MT_NORMAL) continue;
            const auto& sphere = v->vis.sphere;
            const float d = view.position.distance_to_sqr(sphere.P);
            if (!Near(sphere.R, d)) continue;
            if (auto* e = element(v, d))
                scratch.push_back({v, e, sphere.R * sphere.R / (d + 1.f)});
        }
    });
    const size_t count = std::min(MaxAnchors, scratch.size());
    std::partial_sort(scratch.begin(), scratch.begin() + count, scratch.end(), [](const Anchor& a, const Anchor& b)
    {
        return a.score == b.score ? std::less<Visual*>{}(a.visual, b.visual) : a.score > b.score;
    });
    scratch.resize(count);
    if (scratch != anchors)
    {
        phases.clear();
        stale = true;
        anchors.swap(scratch);
    }
}

static void Classify()
{
    phases.emplace_back();
    auto& phase = phases.back();
    phase.jitter = pendingJitter;
    u32 tested = 0;
    Visit([&](auto& items, auto element)
    {
        for (const auto& item : items)
        {
            Visual* v = item.pVisual;
            if (v->Type != MT_NORMAL) continue;
            const auto& sphere = v->vis.sphere;
            const float d = view.position.distance_to_sqr(sphere.P);
            if (Near(sphere.R, d)) continue; // Never cull an occluder.
            auto* e = element(v, d);
            if (!e) continue;
            ++tested;
            if (Hidden(v->vis.box, pendingJitter)) phase.hidden.emplace(v, e);
        }
    });
    if (!reportedReadback)
    {
        Msg("* [PF HiZ] first readback: %u occluders, %u candidates, %u hidden",
            u32(anchors.size()), tested, u32(phase.hidden.size()));
        reportedReadback = true;
    }
}

static void Apply(const Phase& phase)
{
    if (phase.hidden.empty()) return;
    u32 rejected = 0;
    Visit([&](auto& items, auto element)
    {
        const auto end = std::remove_if(items.begin(), items.end(), [&](const auto& item)
        {
            Visual* v = item.pVisual;
            const auto found = phase.hidden.find(v);
            return found != phase.hidden.end() &&
                element(v, view.position.distance_to_sqr(v->vis.sphere.P)) == found->second;
        });
        rejected += u32(items.end() - end);
        items.erase(end, items.end());
    });
    if (rejected && !reportedReject)
    {
        Msg("* [PF HiZ] first rejection: %u static draws, %u occluders, %ux%u", rejected,
            u32(anchors.size()), view.width, view.height);
        reportedReject = true;
    }
}

static bool Eligible()
{
    if (!g_pGameLevel || !g_pGamePersistent || !g_pGamePersistent->Environment().CurrentEnv ||
        g_pGamePersistent->Environment().CurrentEnv->rain_density != 0.f ||
        !RImplementation.pLastSector || RImplementation.phase != CRender::PHASE_NORMAL ||
        Device.dwPrecacheFrame || Device.Paused() || !Device.b_is_Active ||
        Device.hudViewportData.isRenderActive || Device.hudViewportData.isRenderProcess ||
        Device.hudViewportData.renderZoomRotateFactor != 0.f ||
        !psDeviceFlags.test(rsDrawStatic) || ps_r2_ls_flags.test(R2FLAG_ZFILL) ||
        ps_r2_ls_flags_ext.test(R2FLAGEXT_WIREFRAME) || !RDepth || RCache.get_ZB() != RDepth ||
        !std::isfinite(ps_r_taa_jitter.x) || !std::isfinite(ps_r_taa_jitter.y))
        return false;
    return !memcmp(&RCache.get_xform_view(), &Device.mView, sizeof(Fmatrix)) &&
        !memcmp(&RCache.get_xform_project(), &Device.mProject, sizeof(Fmatrix));
}
} // namespace Detail

void RegisterOpaque(Shader* shader)
{
    if (shader && Detail::Enabled()) Detail::opaque.insert(shader);
}

void Reset(bool clearLevel)
{
    using namespace Detail;
    Invalidate();
    pending = failed = false;
    gpu = GPU{};
    pyramid.clear();
    scratch.clear();
    if (clearLevel) opaque.clear();
}

void Initialize()
{
    using namespace Detail;
    if (!Enabled())
    {
        if (!reportedStatus) Msg("* [PF HiZ] disabled by -pf_no_hiz");
        reportedStatus = true;
        return;
    }
    if (failed || !RDevice || !RContext || opaque.empty()) return;
    if (RDevice->GetFeatureLevel() < D3D_FEATURE_LEVEL_11_0) { Fail(E_NOTIMPL); return; }
    const u32 w = u32(RCache.get_width()), h = u32(RCache.get_height());
    if (w < 16 || h < 16 || w > 8192 || h > 8192 || (w == gpu.width && h == gpu.height)) return;
    Invalidate();
    pending = false;
    const HRESULT hr = CreateResources(RDevice, w, h);
    if (FAILED(hr)) { Fail(hr); return; }
    if (!reportedStatus)
    {
        Msg("* [PF HiZ] ready (%s): private depth %ux%u, %u opaque materials",
            strstr(Core.Params, "-pf_hiz") ? "QA" : "default", w, h, u32(opaque.size()));
        reportedStatus = true;
    }
}

void Filter()
{
    using namespace Detail;
    if (!Enabled() || failed || opaque.empty()) return;
    if (!Eligible()) { Invalidate(); return; }
    if (RCache.get_width() != gpu.width || RCache.get_height() != gpu.height) Initialize();
    if (!gpu.depth || RCache.get_width() != gpu.width || RCache.get_height() != gpu.height) return;

    const View current{Device.mFullTransform, Device.mView, Device.mProject, Device.vCameraPosition,
        g_pGameLevel, RImplementation.pLastSector, StaticMask::revision(g_pGameLevel->ObjectSpace.GetStaticModel()),
        gpu.width, gpu.height};
    if (!steady || lastFrame + 1 != Device.dwFrame || !view.same(current))
    {
        Invalidate();
        view = current;
    }
    lastFrame = Device.dwFrame;
    if (steady < Warmup) { ++steady; return; }

    ID3D11DeviceContext* ctx = RContext;
    D3D11_DEPTH_STENCIL_VIEW_DESC desc{};
    RDepth->GetDesc(&desc);
    if (desc.ViewDimension != D3D11_DSV_DIMENSION_TEXTURE2D ||
        desc.Format != DXGI_FORMAT_D24_UNORM_S8_UINT || desc.Texture2D.MipSlice != 0)
    {
        Invalidate();
        return;
    }
    D3D11_VIEWPORT viewport{};
    UINT n = 1;
    ctx->RSGetViewports(&n, &viewport);
    if (n != 1 || viewport.TopLeftX != 0 || viewport.TopLeftY != 0 ||
        viewport.Width != view.width || viewport.Height != view.height ||
        viewport.MinDepth != 0 || viewport.MaxDepth != 1)
    {
        Invalidate();
        return;
    }
    SelectAnchors();
    if (anchors.empty()) return;
    if (pending && ReadDepth(ctx)) Classify();
    if (failed) return;
    const Jitter jitter{ps_r_taa_jitter.x, ps_r_taa_jitter.y};
    for (const auto& phase : phases)
    {
        if (phase.jitter == jitter)
        {
            Apply(phase);
            return;
        }
    }
    if (!pending && phases.size() < MaxPhases)
        Capture(ctx, jitter);
}
} // namespace PFHiZ
