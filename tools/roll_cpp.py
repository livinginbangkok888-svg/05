D='/home/claude/vst/N00000-V59/plugin/Source/engine/'
def ed(fn, pairs):
    p=D+fn; s=open(p,encoding='utf-8').read()
    for o,n in pairs:
        assert s.count(o)==1,(fn,o[:90]); s=s.replace(o,n)
    open(p,'w',encoding='utf-8').write(s)
ed('Dsp2.h',[("static const int GDKN = 31, GDSF = 21,","static const int GDKN = 31, GDSF = 27,")])
p=D+'GGlitch.h'; s=open(p).read()
o="        const double v0 = rv > 0 ? 1 - rv : 1, v1 = rv < 0 ? 1 + rv : 1,"
n="""        { const int bm = toI32 (A[(size_t) (o0 + 25)]); if (bm > 0) { const int nb = (int) clamp ((double) toI32 (A[(size_t) (o0 + 26)]), 2, 64); const double R = 0.8, hh = (nb - 1) / 2.0; double Dw[64]; double tot = 0; for (int k = 0; k < nb; k++) { const double w = bm == 1 ? std::pow (R, (double) k) : bm == 2 ? std::pow (R, (double) (nb - 1 - k)) : std::pow (R, hh - std::abs (k - hh)); Dw[k] = w; tot += w; } Q = 0; double xb = 0; for (int k = 0; k < nb && Q < 150; k++) { Hh[Q++] = xb; xb += Dw[k] / tot * rs; } } }
        static const int GDVWL[8] = { 0, -2, -3, -4, 4, 2, 8, 16 };
        const double pc = A[(size_t) (o0 + 21)]; const int vw = toI32 (A[(size_t) (o0 + 22)]); const double vwl = GDVWL[(int) clamp ((double) toI32 (A[(size_t) (o0 + 23)]), 0, 7)], vwd = A[(size_t) (o0 + 24)];
""" + o
assert s.count(o)==1; s=s.replace(o,n)
o="g = std::max (0.04, v0 + (v1 - v0) * uu);"
assert s.count(o)==1; s=s.replace(o,"g = std::max (0.04, (v0 + (v1 - v0) * uu) * (vw > 0 && vwd > 0 ? 1 - vwd * (1 - gdWave (vw, vwl > 0 ? Hh[q] / vwl : vwl < 0 ? Hh[q] / std::max (rs, 1e-9) * -vwl : Hh[q] / std::max (rs, 1e-9), q)) : 1));")
o="pit + rp * q + (ao && odd"
assert s.count(o)==1; s=s.replace(o,"pit + (pc != 0 && Q > 1 ? rp * (Q - 1) * (pc >= 0 ? std::pow (u, 1 + pc * 3) : 1 - std::pow (1 - u, 1 - pc * 3)) : rp * q) + (ao && odd")
# gdWave helper before the first struct/class in file
fn="""static inline double gdWave (int k, double p, int q) { p = p - std::floor (p); switch (k) { case 1: return 0.5 - 0.5 * std::cos (2 * M_PI * p); case 2: return 1 - std::abs (2 * p - 1); case 3: return p < 0.5 ? 1 : 0; case 4: return 1 - p; case 5: return p; case 6: return std::abs (2 * p - 1); case 7: return 1 - std::pow (p, 4); case 8: return std::pow (1 - p, 4); case 9: return 1 - p * p * (3 - 2 * p); case 10: return std::round (std::abs (2 * p - 1) * 5) / 5; case 11: { const double h = std::sin ((q + 1) * 12.9898) * 43758.5453; return h - std::floor (h); } case 12: return p < 0.9 ? 1 : 0.1; case 13: return std::pow (std::sin (M_PI * p), 3); default: return 1; } }
"""
import re
m=re.search(r'\n(struct|class) ', s); s=s[:m.start()+1]+fn+s[m.start()+1:]
open(p,'w').write(s); print('ok')
