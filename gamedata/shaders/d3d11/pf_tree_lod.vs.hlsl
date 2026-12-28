// SSS tree wind / ascii1457; IX-Ray adapter by Hardcoon (2026-10-22).
// COP_ENGINE_PATCH: COP-ENG-335. Deferred, non-tessellated tree visuals only.
#include "common.hlsli"

cbuffer LodConstants
{
    float3x4 m_xform;
    float3x4 m_xform_v;

    float4 consts;
    float4 wind;
    float4 wave;

    float4 consts_old;
    float4 wave_old;
    float4 wind_old;

    float4 c_scale;
    float4 c_bias;

    float2 c_sun;
}

// Instance zero uses LodConstants, including for all regular DrawIndexed calls.
// Each additional entry has three world rows, three eye-space rows and lighting.
// Separate buffer so singleton draws never have to upload the array.
cbuffer PFExtraTreeConstants
{
    float4 pf_tree_extra[31 * 7];
}

static float3x4 tree_world;
#ifdef PF_TREE_SSS
// The existing wind include derives trunk phase from this instance's height.
#define m_xform tree_world
#include "pf_sss_tree_wind.hlsli"
#undef m_xform
#endif

void main(in v_tree I, out p_bumped_new O, uint instance_id : SV_InstanceID)
{
    tree_world = m_xform;
    float3x4 tree_view = m_xform_v;
    float4 lighting = float4(c_scale.w, c_bias.w, c_sun);
    [branch] if (instance_id != 0)
    {
        uint i = (instance_id - 1) * 7;
        tree_world = float3x4(pf_tree_extra[i], pf_tree_extra[i+1], pf_tree_extra[i+2]);
        tree_view = float3x4(pf_tree_extra[i+3], pf_tree_extra[i+4], pf_tree_extra[i+5]);
        lighting = pf_tree_extra[i+6];
    }
    float4 pos = float4(mul(tree_world, I.P).xyz, 1.0);
    float4 pos_old = pos;

    float2 tc = I.tc.xy * consts.xy;
    float sun = I.Nh.w * lighting.z + lighting.w;
    float hemi = I.Nh.w * lighting.x + lighting.y;

#ifdef USE_TREEWAVE
    float base = tree_world._24;
    float H = pos.y - base;
#ifdef PF_TREE_SSS
    if (PF_SSS_WIND_ENABLED > 0.5)
    {
        pos.xyz += pf_sss_tree_motion(pos.xyz, H, tc.y, false);
        pos_old.xyz += pf_sss_tree_motion(pos_old.xyz, H, tc.y, true);
    }
    else
#endif
    {
    float dp = calc_cyclic(wave.w + dot(pos.xyz, wave.xyz));
    float frac = I.tc.z * consts.x;
    float inten = H * dp;

    pos.xz += calc_xz_wave(wind.xz * inten, frac);

    float dp_old = calc_cyclic(wave_old.w + dot(pos_old.xyz, wave_old.xyz));
    float frac_old = I.tc.z * consts_old.x;
    float inten_old = H * dp_old;

    pos_old.xz += calc_xz_wave(wind_old.xz * inten_old, frac_old);
    }
#endif

    float3 Pe = mul(m_V, pos);

    O.tcdh = float4(tc.xy, hemi, sun);
    O.position = float4(Pe, 1.0f);

    float3 N = unpack_bx4(unpack_D3DCOLOR(I.Nh).xyz);

#if defined(USE_BUMP) || defined(USE_TDETAIL_BUMP)
    float3 T = unpack_bx4(unpack_D3DCOLOR(I.T).xyz);
    float3 B = unpack_bx4(unpack_D3DCOLOR(I.B).xyz);

    float3x3 xform = mul((float3x3)tree_view, float3x3(
        T.x, B.x, N.x,
        T.y, B.y, N.y,
        T.z, B.z, N.z));

    O.M1 = xform[0];
    O.M2 = xform[1];
    O.M3 = xform[2];
#else
	N = mul((float3x3)tree_view, N);

    O.M1 = N.xxx;
    O.M2 = N.yyy;
    O.M3 = N.zzz;
#endif

    O.hpos = mul(m_VP, pos);

    O.hpos_curr = O.hpos;
    O.hpos_old = mul(m_VP_old, pos_old);

    O.hpos.xy += m_taa_jitter.xy * O.hpos.w;

    O.snow_mask = normalize(mul((float3x3)tree_world, N)).y;
}
