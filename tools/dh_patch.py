import sys
p_in,p_out=sys.argv[1],sys.argv[2]
s=open(p_in,encoding='utf-8').read()
def rep(old,new,cnt=1):
    global s
    c=s.count(old); assert c==cnt,('count',c,old[:100]); s=s.replace(old,new)
DH=open('/home/claude/dh/dh_js.txt').read()
# parámetros nuevos (después de drive)
rep("['drive', 'DRIVE', 0, 1, 0, 'l', '', 'INPUT'], ['chorus',",
    "['drive', 'DRIVE', 0, 1, 0, 'l', '', 'INPUT'], ['dsmode', 'DIST MODE', 0, 14, 0, ['TUBE', 'SOFT CLIP', 'HARD CLIP', 'DIODE 1', 'DIODE 2', 'LIN FOLD', 'SIN FOLD', 'ZERO-SQUARE', 'DOWNSAMPLE', 'ASYM', 'RECTIFY', 'X-SHAPER', 'X-SHAPER ASYM', 'SINE SHAPER', 'STOMP BOX'], '', 'INPUT'], ['dsmix', 'DIST MIX', 0, 1, 1, 'l', '', 'INPUT'],\n"
    "  ['dspf', 'DIST FILTER', 0, 2, 0, ['OFF', 'PRE', 'POST'], '', 'INPUT'], ['dsft', 'DIST FILTER TYPE', 0, 2, 0, ['LP', 'BP', 'HP'], '', 'INPUT'], ['dsff', 'DIST FILTER FREQ', 40, 18000, 2500, 'e', 'Hz', 'INPUT'], ['dsfq', 'DIST FILTER Q', 0, 1, 0.15, 'l', '', 'INPUT'],\n"
    "  ['hymix', 'HYPER MIX', 0, 1, 0, 'l', '', 'INPUT'], ['hyrate', 'HYPER RATE', 0.05, 8, 0.8, 'e', 'Hz', 'INPUT'], ['hydet', 'HYPER DETUNE', 0, 1, 0.25, 'l', '', 'INPUT'], ['hyuni', 'HYPER UNISON', 2, 7, 4, 'i', '', 'INPUT'], ['hysize', 'DIMENSION SIZE', 0, 1, 0.5, 'l', '', 'INPUT'], ['hydmix', 'DIMENSION MIX', 0, 1, 0, 'l', '', 'INPUT'], ['chorus',")
rep("['drv', ['drive']], ['cho', ['chorus']]","['drv', ['drive', 'dsmode', 'dsmix', 'dspf', 'dsft', 'dsff', 'dsfq', 'hymix', 'hyrate', 'hydet', 'hyuni', 'hysize', 'hydmix']], ['cho', ['chorus']]")
# DSP
rep("const RTP = [['rt_eq', FXB.EQ],", DH+"const RTP = [['rt_eq', FXB.EQ],")
rep("f.drv = 1 + S[I.drive] * 7; f.dnrm = 1 / Math.tanh(f.drv * 0.35) * 0.35; f.dAm = S[I.drive] < 1e-4 ? 0 : Math.min(1, S[I.drive] * 10);",
    "f.dhK = f.dhK || new Float64Array(24); f.dAm = dhCoef(S, sr, f.dhK) ? 1 : 0;")
rep("if (m & FXB.DRV) { const am = e.drx ? f.dAm * e.dvA[this.ix] : f.dAm; l += (Math.tanh(l * f.drv) * f.dnrm - l) * am; r += (Math.tanh(r * f.drv) * f.dnrm - r) * am; }",
    "if (m & FXB.DRV) { const D = this.dh || (this.dh = new DsHy(this.sr, 7 + this.ix * 131)); D.tick(f.dhK, l, r, e.drx ? e.dvA[this.ix] : 1); l = D.oL; r = D.oR; }")
rep("const drv = 1 + S[I.drive] * 7, dnrm = 1 / Math.tanh(drv * 0.35) * 0.35, dAm = S[I.drive] < 1e-4 ? 0 : Math.min(1, S[I.drive] * 10), chM",
    "const dhP = this.dhPad || (this.dhPad = new DsHy(sr, 3)), dhK = this.dhPK || (this.dhPK = new Float64Array(24)), dAm = dhCoef(S, sr, dhK) ? 1 : 0, chM")
rep("if (dAm > 0 && pRt[5]) { pl += (Math.tanh(pl * drv) * dnrm - pl) * dAm; pr += (Math.tanh(pr * drv) * dnrm - pr) * dAm; }",
    "if (dAm > 0 && pRt[5]) { dhP.tick(dhK, pl, pr, 1); pl = dhP.oL; pr = dhP.oR; }")
open(p_out,'w',encoding='utf-8').write(s); print('ok')
