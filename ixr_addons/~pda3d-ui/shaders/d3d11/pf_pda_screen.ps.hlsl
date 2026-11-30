#include "common.hlsli"
Texture2D s_pdascreen;
SamplerState smp_pda;
float4 pf_pda_params;
struct Input { float2 uv : TEXCOORD0; float4 color : COLOR0; };
float4 main(Input input) : SV_Target
{
    // COP_ENGINE_PATCH: COP-ENG-216 - keep the full native/Lua UI and its cursor together.
    float2 uv = (input.uv - float2(0.111332, 0.047251)) / float2(0.777198, 0.915997);
    // COP_ENGINE_PATCH: COP-ENG-279 - fit the UI and its cursor to the glass.
    // Keep both axes at 996/1024 to preserve the map's aspect ratio.
    uv = float2(14.0 / 1024.0, 10.5 / 768.0) + saturate(uv) * (996.0 / 1024.0);
    float3 screen = s_pdascreen.Sample(smp_pda, uv).rgb;
    // COP_ENGINE_PATCH: COP-ENG-219 - power fades the opaque display from black.
    float3 displayColor = saturate(screen) * saturate(pf_pda_params.x) * saturate(pf_pda_params.y);
    return float4(detonemap(displayColor), 1.f);
}
