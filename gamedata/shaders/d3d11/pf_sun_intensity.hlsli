#ifndef PF_SUN_INTENSITY_INCLUDED
#define PF_SUN_INTENSITY_INCLUDED

#ifndef PF_SSS_COMMON_INCLUDED
uniform float4 pf_sss_shadow;
#endif

// The R4 binding is independent of the screen-space shadow switches.
// The slider maps 0..2 to 0..1, with exactly 0.5 for the original lighting.
float pf_shadow_strength()
{
    return 2.0f * saturate(pf_sss_shadow.z);
}

float pf_outdoor_weight(float hemi, float depth)
{
    // Do not fill the HUD or introduce sunlight through roofs in enclosed rooms.
    return depth < 0.02f ? 0.0f : smoothstep(0.12f, 0.48f, hemi);
}

// Alpha normally carries sun visibility. Keep zero reserved for pixels that the
// sun pass never touched (sun off, stencil rejected). The smallest normal FP16
// value avoids a zero for full umbra without changing direct illumination.
static const float PF_SUN_PRESENT = 1.0f / 16384.0f;
#endif
