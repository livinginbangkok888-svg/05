# 1) Hyper/Dimension en su propia ranura (tarjeta y "Applies to" propios)  2) faders del mixer POST (después de todo)  3) SUB fuera del bus de batería
import sys, re
p_in,p_out=sys.argv[1],sys.argv[2]
s=open(p_in,encoding='utf-8').read()
def rep(old,new,cnt=1):
    global s
    c=s.count(old); assert c==cnt,('count',c,old[:100]); s=s.replace(old,new)
# ---------- parámetros
rep("['rt_ott', 'OTT']].map(([id, n]) => [id, n + ' ROUTE'","['rt_ott', 'OTT'], ['rt_hyp', 'HYPER']].map(([id, n]) => [id, n + ' ROUTE'")
rep("['fon_drv', 'DRIVE ON', 0, 1, 0, OO, '', 'FX ON'],","['fon_drv', 'DRIVE ON', 0, 1, 0, OO, '', 'FX ON'], ['fon_hyp', 'HYPER ON', 0, 1, 0, OO, '', 'FX ON'],")
rep("PD.push(['dech', 'DECIMATE TUNED', 0, 24000, 0, 'l', 'Hz', '']);",
    "PD.push(['dech', 'DECIMATE TUNED', 0, 24000, 0, 'l', 'Hz', '']);\n  /* MIXER: faders POST (después de inserts, sends y sidechains). No tocan los niveles de antes ni lo que detectan los sidechains */\n"
    "  for (const [k, n] of [['pad', 'PAD'], ['g1', 'GRAINS 1'], ['g2', 'GRAINS 2'], ['g3', 'GRAINS 3'], ['gg', 'G-GLITCH'], ['ar', 'ARP'], ['ch', 'CHOPS'], ['vx', 'VOCODER'], ['dly', 'DELAY'], ['vrb', 'REVERB'], ['pdl', 'PITCH DLY']]) PD.push(['mx_' + k, 'MIXER ' + n, 0, 4, 1, 'l', '', 'MIXER']);\n"
    "  for (let t = 1; t <= 8; t++) PD.push(['mx_d' + t, 'MIXER DRUM ' + t, 0, 4, 1, 'l', '', 'MIXER']); PD.push(['mx_db', 'MIXER DRUMS BUS', 0, 4, 1, 'l', '', 'MIXER'], ['mx_sb', 'MIXER SUB', 0, 4, 1, 'l', '', 'MIXER']);")
# SLK: hyper sale de 'drv' y va a su ranura (índice 14)
rep("['drv', ['drive', 'dsmode', 'dsmix', 'dspf', 'dsft', 'dsff', 'dsfq', 'hymix', 'hyrate', 'hydet', 'hyuni', 'hysize', 'hydmix']]","['drv', ['drive', 'dsmode', 'dsmix', 'dspf', 'dsft', 'dsff', 'dsfq']]")
i=s.index('const SLK = ['); d=0; j=i+len('const SLK = ')
while True:
    c=s[j]
    if c=='[': d+=1
    elif c==']':
        d-=1
        if d==0: break
    j+=1
assert s[j-1]==']' and "'ott'" in s[i:j]
s=s[:j]+", ['hyp', ['hymix', 'hyrate', 'hydet', 'hyuni', 'hysize', 'hydmix']]"+s[j:]
rep("DMO: 524288 };","DMO: 524288, HYP: 1048576 };")
rep("['rt_ott', FXB.OTT], ['rt_exp', FXB.EXP]","['rt_ott', FXB.OTT], ['rt_hyp', FXB.HYP], ['rt_exp', FXB.EXP]")
a=s.index('  fxSlots(N) {'); b=a+20+re.search(r'\n  [a-zA-Z]', s[a+20:]).start()
seg=s[a:b]; assert seg.count('k < 14')==3, seg.count('k < 14'); s=s[:a]+seg.replace('k < 14','k < 15')+s[b:]
rep("this.drFx = (Array.isArray(a) ? a : []).slice(0, 48).map(x => ({ k: clamp(x.k | 0, 0, 13),","this.drFx = (Array.isArray(a) ? a : []).slice(0, 48).map(x => ({ k: clamp(x.k | 0, 0, 14),")
# DSP: distorsión y hyper por separado
rep("  return K[0] > 0 || K[12] > 0 || K[16] > 0; }","  return (K[0] > 0 ? 1 : 0) | (K[12] > 0 || K[16] > 0 ? 2 : 0); }")
rep("  tick(K, l, r, g) { const am = K[0] * g;\n    if (am > 0) {","  tick(K, l, r, g) { const am = K[0] * g; /* Distortion */\n    if (am > 0) {")
rep("      if (pf === 2) { l = this.flt(K, l, 0); r = this.flt(K, r, 1); } }\n    const hm = K[12] * g, dm = K[16] * g;",
    "      if (pf === 2) { l = this.flt(K, l, 0); r = this.flt(K, r, 1); } }\n    this.oL = l; this.oR = r; }\n  tickH(K, l, r, g) { const hm = K[12] * g, dm = K[16] * g; /* Hyper / Dimension */")
rep("f.dhK = f.dhK || new Float64Array(24); f.dAm = dhCoef(S, sr, f.dhK) ? 1 : 0;","f.dhK = f.dhK || new Float64Array(24); const dhM_ = dhCoef(S, sr, f.dhK); f.dAm = dhM_ & 1; f.hAm = dhM_ & 2 ? 1 : 0;")
rep("(f.dAm > 0 ? FXB.DRV : 0) | (f.chM > 0.0005","(f.dAm > 0 ? FXB.DRV : 0) | (f.hAm > 0 ? FXB.HYP : 0) | (f.chM > 0.0005")
rep("if (P[I.fon_drv] < 1) act &= ~FXB.DRV;","if (P[I.fon_drv] < 1) act &= ~FXB.DRV; if (P[I.fon_hyp] < 1) act &= ~FXB.HYP;")
rep("if (m & FXB.DRV) { const D = this.dh || (this.dh = new DsHy(this.sr, 7 + this.ix * 131)); D.tick(f.dhK, l, r, e.drx ? e.dvA[this.ix] : 1); l = D.oL; r = D.oR; }",
    "if (m & (FXB.DRV | FXB.HYP)) { const D = this.dh || (this.dh = new DsHy(this.sr, 7 + this.ix * 131)); if (m & FXB.DRV) { D.tick(f.dhK, l, r, e.drx ? e.dvA[this.ix] : 1); l = D.oL; r = D.oR; } if (m & FXB.HYP) { D.tickH(f.dhK, l, r, 1); l = D.oL; r = D.oR; } }")
rep("dAm = dhCoef(S, sr, dhK) ? 1 : 0, chM","dhM = dhCoef(S, sr, dhK), dAm = dhM & 1, hAm = dhM & 2 && P[I.fon_hyp] >= 1 ? 1 : 0, chM")
rep("if (dAm > 0 && pRt[5]) { dhP.tick(dhK, pl, pr, 1); pl = dhP.oL; pr = dhP.oR; }","if (dAm > 0 && pRt[5]) { dhP.tick(dhK, pl, pr, 1); pl = dhP.oL; pr = dhP.oR; } if (hAm > 0 && pRt[14]) { dhP.tickH(dhK, pl, pr, 1); pl = dhP.oL; pr = dhP.oR; }")
# ---------- MIXER POST: ganancias por bloque
rep("  process(L, R, N) {\n    const P = this.P, S = this.S, B = this.B, sr = this.sr, dt = N / sr;",
    "  mxPrep() { const S = this.S, G = this.mxG || (this.mxG = new Float64Array(12)), FG = this.mxFG || (this.mxFG = new Float64Array(8)); let a = 0; for (let k = 0; k < 11; k++) { G[k] = S[MXI[k]]; if (G[k] !== 1) a = 1; } G[11] = a; a = 0; for (let t = 0; t < 8; t++) { FG[t] = S[I['mx_d' + (t + 1)]]; if (FG[t] !== 1) a = 1; } this.mxFGa = a; }\n"
    "  process(L, R, N) {\n    const P = this.P, S = this.S, B = this.B, sr = this.sr, dt = N / sr;")
rep("const RTP = [['rt_eq', FXB.EQ],","const MXI = ['pad', 'g1', 'g2', 'g3', 'gg', 'ar', 'ch', 'vx', 'dly', 'vrb', 'pdl'].map(k => I['mx_' + k]);\nconst RTP = [['rt_eq', FXB.EQ],")
# las ganancias se calculan después del suavizado de parámetros: se llama al principio de haloBlock
rep("  haloBlock(L, R, N) { const EX = this.ext || null;","  haloBlock(L, R, N) { this.mxPrep(); const EX = this.ext || null;")
# sinte: fader al final de cada fuente (antes de medidores y salidas)
rep("let oL, oR; { const MT = this.mtr || (this.mtr = new Float64Array(16));",
    "let oL, oR; { const MXG = this.mxG; if (MXG[11]) { const g0 = MXG[0], g1 = MXG[1], g2 = MXG[2], g3 = MXG[3], g4 = MXG[4]; pl *= g0; pr *= g0; a1 *= g1; b1 *= g1; a2 *= g2; b2 *= g2; a3 *= g3; b3 *= g3; gl = a1 + a2 + a3; gr = b1 + b2 + b3; ggl *= g4; ggr *= g4; ggxl *= g4; ggxr *= g4; arl *= MXG[5]; arr *= MXG[5]; chl *= MXG[6]; chr *= MXG[6]; vxl *= MXG[7]; vxr *= MXG[7]; dl *= MXG[8]; dr *= MXG[8]; d2l *= MXG[10]; d2r *= MXG[10]; vl *= MXG[9]; vr *= MXG[9]; vsl *= MXG[9]; vsr *= MXG[9]; } } /* MIXER: faders post */\n"
    "      { const MT = this.mtr || (this.mtr = new Float64Array(16));")
# batería: fader por pista al final de su cadena (la detección de sends usa la señal antes del fader)
rep("this.drInsFn = tB => { let l = 0, r = 0; const R = this.drR, M = this.drM, F = this.drF;","this.drInsFn = tB => { let l = 0, r = 0; const R = this.drR, M = this.drM, F = this.drF, FG_ = this.mxFG;")
rep("if (!(b > -1e6 && b < 1e6)) b = 0; } l += a; r += b; } this.dr.insL = l;","if (!(b > -1e6 && b < 1e6)) b = 0; } const fg_ = FG_[t]; l += a * fg_; r += b * fg_; } this.dr.insL = l;")
rep("  drIns(N) { const X = this.drFx; if (!X.length && !this.drR) return 0;","  drIns(N) { const X = this.drFx; if (!X.length && !this.drR && !this.mxFGa) return 0;")
rep("this.drR[t].block(this, f); } }\n    return any; }","this.drR[t].block(this, f); } }\n    return any || this.mxFGa; }")
rep("if (m_ > MD[k >> 1]) MD[k >> 1] = m_; }","const mf_ = m_ * this.mxFG[k >> 1]; if (mf_ > MD[k >> 1]) MD[k >> 1] = mf_; }")
# SUB: fuera del bus (no entra en la mezcla de la batería) con su propio fader
rep("{ const ga = this.sbGa; if (ga) y *= ga[this.xi]; } mL += y; mR += y; this.sbY = y;","{ const ga = this.sbGa; if (ga) y *= ga[this.xi]; } this.sbY = y;")
rep("mL += yl; mR += yr; this.sbYL = yl;","this.sbYL = yl;")
rep("const a_ = Math.abs(DR.sbY) * S[I.dr_lvl] * (XO ? 0.5 : 2.5);","const a_ = Math.abs(DR.sbY) * (XO ? 0.8 : 4) * S[I.mx_sb];")
rep("if (DR.sbY) { const g_ = S[I.dr_lvl] * 0.5; L[n] += DR.sbYL * g_; R[n] += DR.sbYR * g_; } continue; }","if (DR.sbY) { const g_ = 0.8 * S[I.mx_sb]; L[n] += DR.sbYL * g_; R[n] += DR.sbYR * g_; } continue; }")
rep("const lv = XO ? 0 : S[I.dr_lvl] * 2.5; let pk = this.drPk;","const lv = XO ? 0 : S[I.dr_lvl] * 2.5 * S[I.mx_db], sbg_ = 4 * S[I.mx_sb]; let pk = this.drPk;")
rep("      L[n] += l; R[n] += r; } /* suma limpia, sin soft-clip */","      L[n] += l + DR.sbYL * sbg_; R[n] += r + DR.sbYR * sbg_; } /* suma limpia, sin soft-clip; el SUB va aparte del bus */")
# worklet: la línea FX de batería recibe los faders de pista (sus fuentes son las pistas) y el fader del bus va a su salida
rep("E3.P[F.I.bpm]=E0.P[F.I.bpm];","E3.P[F.I.bpm]=E0.P[F.I.bpm];for(let t=0;t<8;t++)E3.P[F.MXT[t]]=E0.P[F.I[\"mx_d\"+(t+1)]];")
rep("E3.process(this.tl,this.tR2,n);E3.ekOut(this.tl,this.tR2,n);{","E3.process(this.tl,this.tR2,n);E3.ekOut(this.tl,this.tR2,n);{const gB=E0.S[F.I.mx_db];if(gB!==1)for(let j=0;j<n;j++){this.tl[j]*=gB;this.tR2[j]*=gB}}{")
rep("return { melVary, SLK,","const MXT = ['pad', 'g1', 'g2', 'g3', 'gg', 'ar', 'ch', 'vx'].map(k => I['mx_' + k]); /* en la línea FX de batería, la pista t entra como la fuente t */\n  return { MXT, melVary, SLK,")
open(p_out,'w',encoding='utf-8').write(s); print('ok')
