#include "common.hlsli"
struct vf
{
    float4 hpos : SV_Position;
    float2 tc0 : TEXCOORD0;
    float3 T : TEXCOORD1;
    float3 B : TEXCOORD2;
    float3 N : TEXCOORD3;
    float3 P : TEXCOORD4;
};
float4 main(vf I) : SV_Target
{
    // Reuse a plain dark patch of the installed TV atlas, always opaque.
    float2 uv = float2(0.06, 0.58) + saturate(I.tc0) * float2(0.5, 0.36);
    float3 rgb = s_base.Sample(smp_base, uv).rgb * 0.2;
    float fog = saturate(length(I.P - eye_position) * fog_params.w + fog_params.x);
    return float4(lerp(rgb, fog_color.xyz, fog), 1);
}
