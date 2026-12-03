import re, os
D='/home/claude/vst/N00000-V59/plugin/Source/engine/'
def ed(fn, pairs):
    p=D+fn; s=open(p,encoding='utf-8').read()
    for o,n in pairs:
        c=s.count(o); assert c==1,(fn,c,o[:100]); s=s.replace(o,n)
    open(p,'w',encoding='utf-8').write(s)
# ---- FxRack: switch
p=D+'FxRack.h'; s=open(p,encoding='utf-8').read()
a=s.index('  template <class E> void run (E& e, int m, const FxFrame& f) {'); b=s.index('    t++; oL = l; oR = r; }',a)
body=s[a:b]; he=body.index('\n')+1; hdr=body[:he]; rest=body[he:]
M=[('EQ','    if (m & FXB::EQ) {'),('PRE','    lpF += '),('DSP','    dspG += '),('PHFL','    if ((m & (FXB::PH | FXB::FL))'),('DMO','    if (m & FXB::DMO)'),('WID','    if (m & FXB::WID)'),('DH','    if (m & (FXB::DRV | FXB::HYP))'),('EXP','    if (m & FXB::EXP)'),('CHO','    if (m & FXB::CHO)'),('VOW','    if (m & FXB::VOW)'),('BW','    if (m & FXB::BW)'),('BLR','    if (m & FXB::BLR)'),('TEQ','    if (m & FXB::TEQ)'),('TF','    if (m & FXB::TF)'),('LC','    if (m & FXB::LC)'),('HIS','    if (m & FXB::HIS)'),('LOF','    if (m & FXB::LOF)'),('GAT','    if (m & FXB::GAT)'),('OTT','    if ((m & FXB::OTT)')]
pos=[(rest.index(mk),k) for k,mk in M]; assert [x for x,_ in pos]==sorted(x for x,_ in pos); pos.append((len(rest),'END')); seg={}
for j in range(len(pos)-1): seg[pos[j][1]]=rest[pos[j][0]:pos[j+1][0]]
dh=seg['DH']; assert 'dh->tick (f.dhK, l, r, e.drx ? e.dvA[ix] : 1); l = dh->oL; r = dh->oR; } if (m & FXB::HYP) { dh->tickH (f.dhK, l, r, 1); l = dh->oL; r = dh->oR; } }' in dh, dh
seg['DRV']="    if (m & FXB::DRV) { if (! dh) dh = std::make_unique<DsHy> (sr, 7 + ix * 131); dh->tick (f.dhK, l, r, e.drx ? e.dvA[ix] : 1); l = dh->oL; r = dh->oR; }\n"
seg['HYP']="    if (m & FXB::HYP) { if (! dh) dh = std::make_unique<DsHy> (sr, 7 + ix * 131); dh->tickH (f.dhK, l, r, 1); l = dh->oL; r = dh->oR; }\n"
U=['EQ','DSP','PHFL','DMO','WID','DRV','HYP','EXP','CHO','VOW','BW','BLR','TEQ','TF','LC','HIS','LOF','GAT','OTT']
out=hdr+seg['PRE']+"    const int* U = e.fxU; // orden de la cadena (por defecto el clásico 0..18)\n    for (int q = 0; q < 19; q++) switch (U[q]) {\n"
for i,k in enumerate(U): out+="    case %d: {\n%s    break; }\n"%(i,seg[k])
out+="    default: break; }\n"
s=s[:a]+out+s[b:]; open(p,'w',encoding='utf-8').write(s)
# ---- tabla de módulos
ed('Fx1.h',[("static const RtpDef RTP[17] =","// módulos que el usuario mueve enteros: unidades de la cadena del rack (ver FxRack::run)\nstatic const int FXMOD_N[8] = { 1, 2, 5, 1, 4, 3, 2, 1 }; static const int FXMOD[8][5] = { { 6 }, { 5, 16 }, { 0, 12, 13, 14, 9 }, { 1 }, { 2, 3, 8, 17 }, { 4, 10, 7 }, { 11, 15 }, { 18 } };\nstatic const RtpDef RTP[17] =")])
ed('Engine_decl.inc',[("  std::unique_ptr<DsHy> dhPad; double dhPK[24] {};","  std::unique_ptr<DsHy> dhPad; double dhPK[24] {};\n  int fxU[19] { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18 }; int ordOn = 0; void fxOrd();")])
ed('Engine_h.inl',[("inline void Engine::fxPrep (int N,","// orden de la cadena de efectos (módulos que mueve el usuario); si el orden guardado no es válido, el clásico\ninline void Engine::fxOrd() { bool ok = P[I::fxord_on] >= 1; if (ok) { int seen = 0; for (int q = 0; q < 8; q++) { const double v = jround (P[(size_t) (I::fxo1 + q)]); if (! (v >= 0 && v < 8) || ((seen >> (int) v) & 1)) { ok = false; break; } seen |= 1 << (int) v; } } ordOn = ok ? 1 : 0;\n"
  "  if (ok) { int n = 0; for (int q = 0; q < 8; q++) { const int md = (int) jround (P[(size_t) (I::fxo1 + q)]); for (int j = 0; j < FXMOD_N[md]; j++) fxU[n++] = FXMOD[md][j]; } } else for (int q = 0; q < 19; q++) fxU[q] = q; }\ninline void Engine::fxPrep (int N,"),
  ("  if (! hasExt) fxM[0] &= FXB::GAT;","  fxOrd(); if (! hasExt && ! ordOn) fxM[0] &= FXB::GAT;"),
  ("if (s == 0 && ! hasExt) mm &= FXB::GAT | xb;","if (s == 0 && ! hasExt && ! ordOn) mm &= FXB::GAT | xb;")])
ed('Engine_i.inl',[("pRt[(size_t) k] = EX ? 0 : toI32 (P[(size_t) rtpIdx[k]]) & 1;","pRt[(size_t) k] = EX || ordOn ? 0 : toI32 (P[(size_t) rtpIdx[k]]) & 1;")])
ed('Engine_e.inl',[("  const int eqP = toI32 (P[I::rt_eq]) & 1;","  fxOrd(); const int ordP = ordOn ? 0 : 1, eqP = toI32 (P[I::rt_eq]) & ordP;"),
  ("cWidth = (toI32 (P[I::rt_wid]) & 1) ?","cWidth = (toI32 (P[I::rt_wid]) & ordP) ?"),
  ("dspT = P[I::dspon] >= 1 && (toI32 (P[I::rt_dsp]) & 1) ? 1 : 0;","dspT = P[I::dspon] >= 1 && (toI32 (P[I::rt_dsp]) & ordP) ? 1 : 0;"),
  ("const bool phOn = P[I::phon] >= 1 && (toI32 (P[I::rt_ph]) & 1) != 0, flOn = P[I::flon] >= 1 && (toI32 (P[I::rt_fl]) & 1) != 0;","const bool phOn = P[I::phon] >= 1 && (toI32 (P[I::rt_ph]) & ordP) != 0, flOn = P[I::flon] >= 1 && (toI32 (P[I::rt_fl]) & ordP) != 0;")])
print('ok')
