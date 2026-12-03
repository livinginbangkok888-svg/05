d='/home/claude/vst/N00000-V59/plugin/Source/engine/'
def ed(f,pairs):
    s=open(d+f).read()
    for o,n in pairs:
        assert s.count(o)==1,(f,s.count(o),o[:80]); s=s.replace(o,n)
    open(d+f,'w').write(s)
ed('Dsp2.h',[("GDSF = 27,","GDSF = 29,")])
ed('GGlitch.h',[("const double pc = A[(size_t) (o0 + 21)];","const double pc = A[(size_t) (o0 + 21)]; const int vt = toI32 (A[(size_t) (o0 + 27)]), vi = toI32 (A[(size_t) (o0 + 28)]);"),
 ("vel * g, ","vel * (vt == 1 ? 1.0 : g), "),
 ("fr != 0 ? std::pow (2.0, -fr * 4 * u) : 1, sv, so,","(fr != 0 ? std::pow (2.0, -fr * 4 * u) : 1.0) * (vt != 0 ? std::pow (2.0, (vi != 0 ? -std::min (1.0, g) : std::min (1.0, g) - 1) * 6) : 1.0), sv, so,")])
print('ok')
