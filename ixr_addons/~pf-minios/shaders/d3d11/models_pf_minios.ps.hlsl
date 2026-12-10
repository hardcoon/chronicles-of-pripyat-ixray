#include "common.hlsli"
#ifndef PF_MINIOS_PANEL_ASPECT
#define PF_MINIOS_PANEL_ASPECT (4.0/3.0)
#endif
// Reuse the TV geometry and RGB upload, with the VM's current dimensions.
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
    uint width, height;
    s_base.GetDimensions(width, height);
    float aspect = float(width) / max(1.0, float(height));
    float2 uv = I.tc0;
    if (aspect > PF_MINIOS_PANEL_ASPECT) uv.y = (uv.y - 0.5) * aspect / PF_MINIOS_PANEL_ASPECT + 0.5;
    else uv.x = (uv.x - 0.5) * PF_MINIOS_PANEL_ASPECT / aspect + 0.5;
    float3 rgb = 0;
    if (all(uv >= 0) && all(uv <= 1)) rgb = s_base.Sample(smp_base, uv).rgb;
    float fog = saturate(length(I.P - eye_position) * fog_params.w + fog_params.x);
    return float4(lerp(rgb, fog_color.xyz, fog), 1);
}
