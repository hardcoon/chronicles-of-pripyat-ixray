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
    // The existing player supplies a 640x360 RGB frame and availability alpha.
    // Unit UVs and the panel's 16:9 geometry need no CRT atlas correction.
    float4 frame = s_base.Sample(smp_base, I.tc0);
    float3 rgb = frame.a > 0.5 ? frame.rgb : float3(0, 0, 0);
    float fog = saturate(length(I.P - eye_position) * fog_params.w + fog_params.x);
    return float4(lerp(rgb, fog_color.xyz, fog), 1);
}
