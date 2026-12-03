# Orden de efectos por módulos (JS): la cadena de inserción se recorre en el orden que elige el usuario
import sys, re
p_in,p_out=sys.argv[1],sys.argv[2]
s=open(p_in,encoding='utf-8').read()
def rep(old,new,cnt=1):
    global s
    c=s.count(old); assert c==cnt,('count',c,old[:120]); s=s.replace(old,new)
# ---- parámetros
rep("PD.push(['mx_db', 'MIXER DRUMS BUS', 0, 4, 1, 'l', '', 'MIXER'], ['mx_sb', 'MIXER SUB', 0, 4, 1, 'l', '', 'MIXER']);",
    "PD.push(['mx_db', 'MIXER DRUMS BUS', 0, 4, 1, 'l', '', 'MIXER'], ['mx_sb', 'MIXER SUB', 0, 4, 1, 'l', '', 'MIXER']);\n"
    "  /* ORDEN DE EFECTOS: 8 módulos que el usuario mueve enteros (fxo1 = el que va primero ...). fxord_on 0 = orden clásico de versiones anteriores */\n"
    "  PD.push(['fxord_on', 'FX ORDER ON', 0, 1, 0, 'l', '', 'FX ORDER']); for (let q = 1; q <= 8; q++) PD.push(['fxo' + q, 'FX ORDER ' + q, 0, 7, q - 1, 'l', '', 'FX ORDER']);")
# ---- rack: bloques en switch
a=s.index('  run(e, m, f) { let l = this.iL, r = this.iR; const sr = this.sr, S = f.S, f0 = this.fx[0], f1 = this.fx[1];')
end_m='    this.t++; this.oL = l; this.oR = r; }\n'
b=s.index(end_m,a)
body=s[a:b]
hdr_end=body.index('\n')+1
hdr=body[:hdr_end]; rest=body[hdr_end:]
M=[('EQ','    if (m & FXB.EQ) {'),('PRE','    this.lpF += '),('DSP','    this.dspG += '),('PHFL','    if ((m & (FXB.PH | FXB.FL))'),('DMO','    if (m & FXB.DMO)'),('WID','    if (m & FXB.WID)'),('DH','    if (m & (FXB.DRV | FXB.HYP))'),('EXP','    if (m & FXB.EXP)'),('CHO','    if (m & FXB.CHO)'),('VOW','    if (m & FXB.VOW)'),('BW','    if (m & FXB.BW)'),('BLR','    if (m & FXB.BLR)'),('TEQ','    if (m & FXB.TEQ)'),('TF','    if (m & FXB.TF)'),('LC','    if (m & FXB.LC)'),('HIS','    if (m & FXB.HIS)'),('LOF','    if (m & FXB.LOF)'),('GAT','    if (m & FXB.GAT)'),('OTT','    if ((m & FXB.OTT)')]
pos=[]; 
for k,mk in M:
    i=rest.index(mk); pos.append((i,k))
assert [p for p,_ in pos]==sorted(p for p,_ in pos)
pos.append((len(rest),'END')); seg={}
for j in range(len(pos)-1): seg[pos[j][1]]=rest[pos[j][0]:pos[j+1][0]]
dh=seg['DH']; assert dh.startswith('    if (m & (FXB.DRV | FXB.HYP)) { const D = this.dh || (this.dh = new DsHy(this.sr, 7 + this.ix * 131)); if (m & FXB.DRV) {'), dh
seg['DRV']="    if (m & FXB.DRV) { const D = this.dh || (this.dh = new DsHy(this.sr, 7 + this.ix * 131)); D.tick(f.dhK, l, r, e.drx ? e.dvA[this.ix] : 1); l = D.oL; r = D.oR; }\n"
seg['HYP']="    if (m & FXB.HYP) { const D = this.dh || (this.dh = new DsHy(this.sr, 7 + this.ix * 131)); D.tickH(f.dhK, l, r, 1); l = D.oL; r = D.oR; }\n"
assert 'D.tick(f.dhK, l, r, e.drx ? e.dvA[this.ix] : 1); l = D.oL; r = D.oR; } if (m & FXB.HYP) { D.tickH(f.dhK, l, r, 1); l = D.oL; r = D.oR; } }' in dh
U=['EQ','DSP','PHFL','DMO','WID','DRV','HYP','EXP','CHO','VOW','BW','BLR','TEQ','TF','LC','HIS','LOF','GAT','OTT']
out=hdr+seg['PRE']+"    const U = e.fxU || FXU0; /* orden de la cadena: e.fxU (por defecto el clásico 0..18) */\n    for (let q = 0; q < 19; q++) switch (U[q]) {\n"
for i,k in enumerate(U):
    out+="    case %d: {\n%s    break; }\n"%(i,seg[k])
out+="    }\n"
s=s[:a]+out+s[b:]
# ---- tabla de módulos y cálculo del orden (una vez por bloque)
rep("const FXB = {","/* módulos que se mueven enteros: unidades de la cadena (0 EQ,1 DSP,2 PH/FL,3 mod bat.,4 width,5 drive,6 hyper,7 expander,8 chorus,9 formant,10 binaural,11 blur,12 EQ8 pista,13 filtro pista,14 low cut,15 hiss,16 lo-fi,17 gate,18 OTT) */\nconst FXU0 = new Int32Array(19).map((_, i) => i), FXMOD = [[6], [5, 16], [0, 12, 13, 14, 9], [1], [2, 3, 8, 17], [4, 10, 7], [11, 15], [18]];\nconst FXB = {")
rep("    if (!this.ext) this.fxM[0] &= FXB.GAT;",
    "    this.fxOrd(); if (!this.ext && !this.ordOn) this.fxM[0] &= FXB.GAT; /* con orden propio el pad pasa entero por el rack, en el orden elegido */")
rep("  fxSlots(N) {","  /* orden de la cadena de efectos (módulos que el usuario mueve); si el orden guardado no es válido, el clásico */\n"
    "  fxOrd() { const P = this.P, U = this.fxU || (this.fxU = new Int32Array(19)); let ok = P[I.fxord_on] >= 1; if (ok) { let seen = 0; for (let q = 0; q < 8; q++) { const v = Math.round(P[I['fxo' + (q + 1)]]); if (!(v >= 0 && v < 8) || (seen >> v) & 1) { ok = false; break; } seen |= 1 << v; } } this.ordOn = ok ? 1 : 0;\n"
    "    if (ok) { let n = 0; for (let q = 0; q < 8; q++) { const M = FXMOD[Math.round(P[I['fxo' + (q + 1)]])]; for (let j = 0; j < M.length; j++) U[n++] = M[j]; } } else for (let q = 0; q < 19; q++) U[q] = q; }\n  fxSlots(N) {")
rep("if (s === 0 && !this.ext) mm &= FXB.GAT | xb;","if (s === 0 && !this.ext && !this.ordOn) mm &= FXB.GAT | xb;")
rep("pRt[k] = EX ? 0 : (P[I[RTP[k][0]]] | 0) & 1;","pRt[k] = EX || this.ordOn ? 0 : (P[I[RTP[k][0]]] | 0) & 1;")
# cadena original del pad (render): fuera cuando hay orden propio
rep("const eqP = (P[I.rt_eq] | 0) & 1,","this.fxOrd(); const ordP = this.ordOn ? 0 : 1, eqP = (P[I.rt_eq] | 0) & ordP,")
rep("cWidth = (P[I.rt_wid] | 0) & 1 ? clamp(S[I.mwidth], 0, 2) : 1,","cWidth = (P[I.rt_wid] | 0) & ordP ? clamp(S[I.mwidth], 0, 2) : 1,")
rep("dspT = P[I.dspon] >= 1 && ((P[I.rt_dsp] | 0) & 1) ? 1 : 0;","dspT = P[I.dspon] >= 1 && ((P[I.rt_dsp] | 0) & ordP) ? 1 : 0;")
rep("const phOn = P[I.phon] >= 1 && ((P[I.rt_ph] | 0) & 1) !== 0, flOn = P[I.flon] >= 1 && ((P[I.rt_fl] | 0) & 1) !== 0,","const phOn = P[I.phon] >= 1 && ((P[I.rt_ph] | 0) & ordP) !== 0, flOn = P[I.flon] >= 1 && ((P[I.rt_fl] | 0) & ordP) !== 0,")
open(p_out,'w',encoding='utf-8').write(s); print('ok')
