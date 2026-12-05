-- Use the same projected positions as the video and align with the cabinet.
function normal(shader, t_base, t_second, t_detail)
    shader:begin("models_pf_hf_tv", "models_pf_tv_idle")
        :fog(true):zb(true, true)
        :blend(false, blend.one, blend.zero):sorting(2, true):distort(false)
    -- If both bones are visible on a dropped inventory item, video wins the depth tie.
    shader:dx10zfunc(cmp_func.less)
    shader:dx10texture("s_base", t_base)
    shader:dx10sampler("smp_base")
end
