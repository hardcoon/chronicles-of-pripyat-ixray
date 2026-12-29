#include "common.hlsli"

#if defined(USE_OFFSCREEN_REFLECTIONS) && !defined(USE_SSLR_REFLECTIONS)
#define USE_VIEW_REFLECTIONS
#endif

#include "metalic_roughness_light.hlsli"
#include "metalic_roughness_ambient.hlsli"
#include "reflections.hlsli"
#include "pf_sun_intensity.hlsli"

Texture2D<float> s_occ;
uniform float4 pf_horizon;

struct _input
{
    float4 tc0 : TEXCOORD0;
    float2 tcJ : TEXCOORD1;
    float4 pos2d : SV_POSITION;
};

float4 main(_input I) : SV_Target
{
    IXrayGbuffer O;
    GbufferUnpack(I.tc0.xy, I.pos2d.xy, O);
    float4 lighting = s_accumulator.Load(int3(I.pos2d.xy, 0));
    float3 Light = lighting.xyz;

#ifdef USE_R2_STATIC_SUN
    Light += O.SSS * DirectLight(Ldynamic_color, Ldynamic_dir.xyz, O.Normal, O.View.xyz, O.Color, O.Metalness, O.Roughness, O.F0);
#endif

    float Occ = O.AO * s_occ.SampleLevel(smp_rtlinear, I.tc0.xy, 0.0f).x;

#ifndef USE_LEGACY_LIGHT
	#ifdef USE_SSLR_REFLECTIONS
		float3 SpecularIrradance = s_refl.SampleLevel(smp_rtlinear, I.tc0, 0.0).xyz;
		SpecularIrradance *= rcp(1.00001f - SpecularIrradance);
	#else
		float3 SpecularIrradance = CompureSpecularIrradance(reflect(O.View, O.Normal), O.Hemi, O.Roughness);
	#endif

	float3 DiffuseIrradance = CompureDiffuseIrradance(O.Normal, O.Hemi) + L_ambient.xyz;
    float3 Ambient = AmbientLighting(DiffuseIrradance, SpecularIrradance, max(0.0, dot(O.Normal, -O.View.xyz)), O.Color, O.Metalness, O.Roughness, O.F0);
#else
    float3 Ambient = AmbientLighting(O.View, O.Normal, O.Color, O.Metalness, O.Roughness, O.Hemi, O.F0);
#endif

#ifndef USE_R2_STATIC_SUN
    // Direct light already reaches zero in full shade. Scale only the ambient
    // part there, leaving the sum of local lights and emissive surfaces alone.
    float extra = pf_shadow_strength() - 1.0f;
    if (extra > 0.0f && lighting.a >= PF_SUN_PRESENT)
    {
        float daylight = smoothstep(0.03f, 0.45f, max(L_sun_color.r, max(L_sun_color.g, L_sun_color.b)));
        float shade = 1.0f - saturate(lighting.a);
#ifdef USE_SUNMASK
        // Cloud transmission is at least 0.25 before gamma, even in clear pixels.
        shade = 1.0f - smoothstep(0.0f, PushGamma(0.25f), lighting.a);
#endif
        Ambient *= 1.0f - 0.8f * extra * shade * daylight * pf_outdoor_weight(O.Hemi, O.Depth);
    }
#endif

    float3 Color = Occ * Ambient + Light;

    float Fog = PushGamma(saturate(O.ViewDist * fog_params.w + fog_params.x));
    Color = lerp(Color, PushGamma(fog_color.xyz), Fog);

#ifdef USE_LEGACY_LIGHT
	Fog *= Fog;
#endif

    // COP-ENG-350. Blend into the rendered sky before R4 drops individual
    // building sections. ViewDist uses the same radial metric as the CPU.
    float edge = saturate(O.ViewDist * pf_horizon.x + pf_horizon.y);
    float fade = edge * edge * (3.0f - 2.0f * edge);
    Fog = lerp(Fog, 1.0f, O.Depth >= 0.02f ? fade * pf_horizon.z : 0.0f);

    return float4(Color, Fog);
}
