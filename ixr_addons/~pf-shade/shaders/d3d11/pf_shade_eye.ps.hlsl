#include "common.hlsli"

struct v2p
{
    float2 tc0 : TEXCOORD0;
    float4 c0 : COLOR0;
};

float4 main(v2p I) : SV_Target
{
    // Match the vertical stitches on the head. Only use the mist map for tint:
    // its last mip levels have solid alpha, even outside the slit.
    float2 uv = I.tc0 - 0.5f;
    // Keep the slit narrow when zoomed and slightly lengthen it when only a few pixels remain.
    float2 footprint = max(fwidth(uv), 0.0001f);
    float distant = smoothstep(0.035f, 0.18f, footprint.y);
    float2 halfSlit = lerp(float2(0.021f, 0.18f), float2(0.038f, 0.25f), distant);
    // Filter over the pixel footprint so subpixel lines fade without flashing.
    float2 overlap = min(uv + 0.5f * footprint, halfSlit) - max(uv - 0.5f * footprint, -halfSlit);
    float2 coverage = saturate(overlap / footprint);
    float alpha = 0.60f * I.c0.a * coverage.x * coverage.y;
    float3 tint = s_base.Sample(smp_base, I.tc0).rgb;
    return PushGamma(float4(tint, alpha));
}
