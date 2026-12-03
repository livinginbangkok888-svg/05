# Length (tamaño de grano) del pitch shifter en Pitch delay (A/B/C) y en el pitch del Delay
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n,c=1):
    global s
    assert s.count(o)==c,(s.count(o),o[:90]); s=s.replace(o,n)
rep("['io_gs', 'IOTA DRAW GRAIN', 20, 400, 90, 'e', 'ms', 'IOTA']);",
    "['io_gs', 'IOTA DRAW GRAIN', 20, 400, 90, 'e', 'ms', 'IOTA']); PD.push(['pdgs', 'PD LENGTH', 0.05, 1, 1, 'e', '', 'PITCH DELAY'], ['pdgs_b', 'PD LENGTH B', 0.05, 1, 1, 'e', '', 'PITCH DELAY'], ['pdgs_c', 'PD LENGTH C', 0.05, 1, 1, 'e', '', 'PITCH DELAY'], ['dlygs', 'DLY PITCH LENGTH', 0.05, 1, 1, 'e', '', 'DLY PITCH']);")
rep("setup(semi, sm, sr) { this.pit = semi; this.W = Math.round(sr * (0.045 + 0.2 * sm));",
    "setup(semi, sm, sr, gs = 1) { this.pit = semi; this.W = Math.max(48, Math.round(sr * (0.045 + 0.2 * sm) * gs));")
rep("this.apd[k] = clamp(Math.round(PSAPL[k] * (1 + 2 * sm) * sr / 48000), 1, 1000); }",
    "this.apd[k] = clamp(Math.round(PSAPL[k] * (1 + 2 * sm) * gs * sr / 48000), 1, 1000); }")
rep("set(on, div, fb, tone, pp, stepBase, pit, pm, sm) {","set(on, div, fb, tone, pp, stepBase, pit, pm, sm, gs = 1) {")
rep("this.ps.setup(pit, sm, sr); }","this.ps.setup(pit, sm, sr, gs); }")
rep("P[IJ('pdpm', x)] | 0, S[IJ('pdsm', x)])","P[IJ('pdpm', x)] | 0, S[IJ('pdsm', x)], S[IJ('pdgs', x)])")
rep("PSd.setup(P[I.dlypit] | 0, S[I.dlysm], sr);","PSd.setup(P[I.dlypit] | 0, S[I.dlysm], sr, S[I.dlygs]);")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
