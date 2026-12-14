-- Opaque inactive TV surface; same forward pass as the active video.
function normal(shader, t_base, t_second, t_detail)
    shader:begin("models_pf_hf_glass", "models_pf_tv_idle")
        :fog(true):zb(true, true)
        :blend(false, blend.one, blend.zero):sorting(2, true):distort(false)
    shader:dx10texture("s_base", t_base)
    shader:dx10sampler("smp_base")
end
