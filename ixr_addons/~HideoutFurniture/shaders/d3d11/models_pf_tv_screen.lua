-- Flat 16:9 panel connected to the existing shared native TV player.
function normal(shader, t_base, t_second, t_detail)
    shader:begin("models_pf_hf_glass", "models_pf_tv_screen")
        :fog(true):zb(true, true)
        :blend(false, blend.one, blend.zero):sorting(2, true):distort(false)
    shader:dx10texture("s_base", "pf_hf_video\\tv_online")
    shader:dx10sampler("smp_base")
end
