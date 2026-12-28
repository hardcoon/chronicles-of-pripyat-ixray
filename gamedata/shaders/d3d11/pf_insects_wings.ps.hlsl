// IX-Ray R4. Draw into the existing UI pass without writing to scene depth.
Texture2D s_base : register(t0);
Texture2D<float> s_position : register(t1);
SamplerState smp_base;
uniform float4 screen_res;
uniform float4 depth_unpack;
uniform float4 L_hemi_color;
uniform float4 L_ambient;
uniform float3 L_sun_color;

float4 main(float2 uv : TEXCOORD0, float4 tint : COLOR0, float4 pixel : SV_Position) : SV_Target
{
    // Integer UVs are a 1/64 metre view-space Z split into two base-128 digits.
    float wingZ = dot(floor(uv), float2(128.0, 1.0)) / 64.0;
    uint width, height;
    s_position.GetDimensions(width, height);
    int2 size = int2(width, height);
    int2 p = clamp(int2(pixel.xy * screen_res.zw * size), int2(0,0), size - 1);
    // Keep fine branches opaque across a one-pixel sampling/jitter boundary.
    float d = s_position.Load(int3(p, 0));
    d = min(d, s_position.Load(int3(max(p - int2(1,0), 0), 0)));
    d = min(d, s_position.Load(int3(min(p + int2(1,0), size - 1), 0)));
    d = min(d, s_position.Load(int3(max(p - int2(0,1), 0), 0)));
    d = min(d, s_position.Load(int3(min(p + int2(0,1), size - 1), 0)));
    clip(d - 0.02); // HUD depth range
    float sceneZ = depth_unpack.x / (d - depth_unpack.y);
    clip(sceneZ - wingZ - 0.025);

    float4 wing = s_base.SampleLevel(smp_base, frac(uv), 0);
    float3 light = tint.rgb;
    if (tint.b < 0.001)
    {
        // The engine mixes the current weather and renderer light settings.
        float3 sky = 0.095 + 0.16 * min(L_hemi_color.rgb, 2.0) + 0.35 * min(L_ambient.rgb, 0.35);
        float3 sun = 0.225 * min(L_sun_color, 2.2);
        light = saturate(1.5 * (sky * tint.r + sun * tint.g));
    }
    return float4(wing.rgb * light, wing.a * tint.a);
}
