-- Same world-space vertex pipeline as the furniture TVs; independent source.
function normal(shader, t_base, t_second, t_detail)
    shader:begin("models_pf_hf_tv", "models_pf_minios_notebook")
        :fog(true):zb(true, true):blend(false, blend.one, blend.zero)
        :sorting(2, true):distort(false)
    shader:dx10texture("s_base", t_base)
    shader:dx10sampler("smp_base")
    shader:dx10sampler("smp_rtlinear")
end
