#include "common.hlsli"
struct PreviewOutput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
    float depth : TEXCOORD1;
    float4 color : COLOR0;
    float twoSided : TEXCOORD2;
};
PreviewOutput main(v_TL input)
{
    PreviewOutput output;
    // COP-ENG-114: engine UI preview tag. Coordinates never enter world space.
    bool cameraRelative = input.Color.a == 0;
    // Cooking requests its original two-sided preview through reserved RGB 255/254/255.
    bool twoSidedUi = cameraRelative && input.Color.r == 1 && input.Color.b == 1 &&
        abs(input.Color.g - 254.0 / 255.0) < 0.5 / 255.0;
    output.position = cameraRelative ? mul(m_P, input.P) : mul(m_WVP, input.P);
    output.uv = input.Tex0;
    output.depth = cameraRelative ? -input.P.z : mul(m_WV, input.P).z;
    output.color = input.Color.bgra;
    output.twoSided = twoSidedUi ? 1 : 0;
    if (twoSidedUi) output.color.g = 1;
    if (cameraRelative) output.color.a = 1;
    // pf_hf_board: each tagged world quad selects one CP1251 byte from RGBA.
    float2 tag = input.Tex0 + float2(512, 1024);
    if (!cameraRelative && all(tag >= 0) && all(tag <= float2(7, 1)))
    {
        uint lane = (uint)(tag.x * 0.5);
        uint code = (uint)round(output.color[lane] * 255);
        float2 localUV = tag - float2(2 * lane, 0);
        output.uv = (float2(code & 15, code >> 4) + localUV) / 16.0;
        output.color = 1;
    }
    return output;
}
