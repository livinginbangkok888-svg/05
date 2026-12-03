d='/home/claude/vst/N00000-V59/plugin/Source/engine/'
def ed(f,pairs):
    s=open(d+f).read()
    for o,n in pairs:
        assert s.count(o)==1,(f,s.count(o),o[:80]); s=s.replace(o,n)
    open(d+f,'w').write(s)
ed('Fx1.h',[("void setup (double semi, double s, double sr) { pit = semi; W = jround (sr * (0.045 + 0.2 * s));","void setup (double semi, double s, double sr, double gs = 1) { pit = semi; W = std::max (48.0, (double) jround (sr * (0.045 + 0.2 * s) * gs));"),
 ("apd[k] = (int) clamp (jround (PSAPL[k] * (1 + 2 * s) * sr / 48000), 1, 1000); }","apd[k] = (int) clamp (jround (PSAPL[k] * (1 + 2 * s) * gs * sr / 48000), 1, 1000); }")])
ed('Fx2.h',[("double stepBase, double pit, int pm, double sm) {","double stepBase, double pit, int pm, double sm, double gs = 1) {"),
 ("ps->setup (pit, sm, sr); }","ps->setup (pit, sm, sr, gs); }"),
 ("struct DI { int on, rt, div, fb, tone, pp, pit, pm, sm, s, l, vrb; }","struct DI { int on, rt, div, fb, tone, pp, pit, pm, sm, s, l, vrb, gs; }"),
 ('J ("pdsm"), J ("spdl"), J ("l_pdly"), J ("pdvrb") };','J ("pdsm"), J ("spdl"), J ("l_pdly"), J ("pdvrb"), J ("pdgs") };'),
 ('J ("sdly"), J ("l_dly"), -1 }; }','J ("sdly"), J ("l_dly"), -1, -1 }; }'),
 ("toI32 (P[D.pit]), toI32 (P[D.pm]), S[D.sm])","toI32 (P[D.pit]), toI32 (P[D.pm]), S[D.sm], S[D.gs])")])
ed('Engine_i.inl',[("PSd.setup (toI32 (P[I::dlypit]), S[I::dlysm], sr);","PSd.setup (toI32 (P[I::dlypit]), S[I::dlysm], sr, S[I::dlygs]);")])
print('ok')
