// Engine: EK (pistas y bus máster), preparación del rack de inserción y Arrange — traducción directa de la web.
#pragma once
namespace mg {
static const char* EKTK[24] = { "on", "amd", "amf", "eqf", "eqg", "eqq", "flm", "flb", "flw", "flq", "lfo", "srr", "brr", "ovt", "ovd", "dse", "dsr", "ton", "mdt", "mdr", "mdd", "mdf", "mdm", "srh" };
static const double EKCRB[6] = { 2, 3, 4, 8, 16, 60 };
inline void Engine::ekTrk (int N) { if (! hasExt) return;
  if (! ekInit) { ekInit = true; for (int t = 0; t < 8; t++) for (int k = 0; k < 24; k++) ekI[t][k] = pidx ("ek" + std::to_string (t + 1) + "_" + EKTK[k]); for (int t = 0; t < 8; t++) ekT.emplace_back (new EkTrk (sr)); for (int c = 0; c < 2; c++) { ekSE[c].assign (4096, 0.f); ekSR[c].assign (4096, 0.f); } ekB.reset (new EkBus (sr)); }
  const double rr = ekRoot, rf = 16.351597831287414 * std::pow (2.0, (rr >= 5 ? rr : rr + 12) / 12); for (int c = 0; c < 2; c++) { std::fill (ekSE[c].begin(), ekSE[c].begin() + N, 0.f); std::fill (ekSR[c].begin(), ekSR[c].begin() + N, 0.f); }
  float* sE[2] = { ekSE[0].data(), ekSE[1].data() }; float* sR[2] = { ekSR[0].data(), ekSR[1].data() };
  for (int t = 0; t < 8; t++) { const int* ix = ekI[t]; auto& tr = *ekT[(size_t) t]; if (P[(size_t) ix[0]] < 1 && tr.A == 0 && ! (P[(size_t) ix[15]] > 0) && ! (P[(size_t) ix[16]] > 0)) continue; auto& vv = ekV; for (int j = 0; j < 24; j++) vv[(size_t) j] = S[(size_t) ix[j]]; vv[0] = P[(size_t) ix[0]]; vv[6] = P[(size_t) ix[6]]; vv[10] = P[(size_t) ix[10]]; vv[13] = P[(size_t) ix[13]]; vv[17] = P[(size_t) ix[17]]; vv[18] = P[(size_t) ix[18]];
    float* a = ext[2 * t]; float* b = ext[2 * t + 1]; if (! a || ! b) continue; tr.run (a, b, N, vv, sE, sR, rf); } }
inline void Engine::ekOut (float* L, float* R, int N) { if (! ekB) return; EkBus& Bb = *ekB;
  const int eOn = P[I::ekm_eon] >= 1 ? 1 : 0, vOn = P[I::ekm_von] >= 1 ? 1 : 0, cOn = P[I::ekm_con] >= 1 ? 1 : 0, qOn = P[I::ekm_qon] >= 1 ? 1 : 0;
  if (! eOn && ! vOn && ! cOn && ! qOn && Bb.eA < 1e-4 && Bb.vA < 1e-4 && Bb.cA < 1e-4 && Bb.qA < 1e-4) return;
  auto& sE = ekSE; auto& sR = ekSR; const double bpmv = std::max (30.0, (P[I::bpm] != 0 && ! std::isnan (P[I::bpm])) ? P[I::bpm] : 120);
  double tE; { double d = std::max (0.0004 * sr, S[I::ekm_etm] / 32 * 60 / bpmv * sr); if (P[I::ekm_eton] >= 1) { const double f0 = 440 * std::pow (2.0, (ekRoot - 9) / 12.0), k = jround (std::log2 (sr / (d * f0))); d = sr / (f0 * std::pow (2.0, k)); } tE = std::min ((double) Bb.dM - 4, d); }
  const double efb = S[I::ekm_efb], ehp = std::exp (-6.283185307179586 * S[I::ekm_ehp] / sr), elp = 1 - std::exp (-6.283185307179586 * S[I::ekm_elp] / sr), epp = S[I::ekm_epp], emd = S[I::ekm_emod], ert = S[I::ekm_ert], erv = S[I::ekm_erv], ewd = S[I::ekm_ewid];
  const double T60 = S[I::ekm_vdec], vsz = 0.35 + 0.95 * S[I::ekm_vsz], vdm = 0.95 - 0.9 * S[I::ekm_vdmp]; const int vpre = (int) std::min ((double) Bb.pd.size() - 2, jround (S[I::ekm_vpre] * 0.001 * sr)); const double vhp = std::exp (-6.283185307179586 * S[I::ekm_vhp] / sr), vlp = 1 - std::exp (-6.283185307179586 * S[I::ekm_vlp] / sr), vgt = S[I::ekm_vgt], vgs = std::max (1.0, S[I::ekm_vgth] * 0.001 * sr), vrt = S[I::ekm_vrt];
  auto& fM = Bb.fM; auto& fG = Bb.fG; for (int i = 0; i < 8; i++) { fM[i] = std::min ((double) Bb.fd[i].size() - 2, jround (EKFDN[i] * vsz * sr / 48000)); fG[i] = std::pow (10.0, -3 * fM[i] / (sr * std::max (0.05, T60))); }
  const double cth = S[I::ekm_cth], cra = EKCRB[(int) clamp (toI32 (P[I::ekm_cra]), 0, 5)], cat = std::exp (-1 / (std::max (0.05, S[I::ekm_cat]) * 0.001 * sr)), crl = std::exp (-1 / (std::max (5.0, S[I::ekm_crl]) * 0.001 * sr)), ckn = S[I::ekm_ckn], cmk = S[I::ekm_cmk], cmx = S[I::ekm_cmx], cdg = 1 + 3 * S[I::ekm_cdr], cdn = 1 / cdg; const int csrc = (int) clamp (toI32 (P[I::ekm_csrc]), 0, 8);
  if (cOn || Bb.cA > 1e-4) { const double w = 2 * PI * std::min (S[I::ekm_chp], sr * 0.45) / sr, cs = std::cos (w), al = std::sin (w) / 1.414, a0 = 1 + al; auto& c = Bb.cc; c[0] = (1 + cs) / 2 / a0; c[1] = -(1 + cs) / a0; c[2] = c[0]; c[3] = -2 * cs / a0; c[4] = (1 - al) / a0; }
  if (qOn || Bb.qA > 1e-4) { ekBq (Bb.qc, 0, 1, S[I::ekm_qlf], S[I::ekm_qlg], 0.71, sr); ekBq (Bb.qc, 5, 0, S[I::ekm_qpf], S[I::ekm_qpg], S[I::ekm_qpq], sr); ekBq (Bb.qc, 10, 2, S[I::ekm_qhf], S[I::ekm_qhg], 0.71, sr); }
  const double qo = std::pow (10.0, S[I::ekm_qout] / 20); const float* scA = csrc > 0 && hasExt ? ext[2 * (csrc - 1)] : nullptr; const float* scB = csrc > 0 && hasExt ? ext[2 * (csrc - 1) + 1] : nullptr; auto& dE = Bb.dL; auto& dR = Bb.dR; const int M = Bb.dM;
  for (int n = 0; n < N; n++) {
    Bb.eA += (eOn - Bb.eA) * 0.002; Bb.vA += (vOn - Bb.vA) * 0.002; Bb.cA += (cOn - Bb.cA) * 0.002; Bb.qA += (qOn - Bb.qA) * 0.002;
    double oL = 0, oR = 0, rvL = sR[0][(size_t) n], rvR = sR[1][(size_t) n];
    if (Bb.eA > 1e-5) { Bb.eP += 0.35 / sr; if (Bb.eP >= 1) Bb.eP -= 1; const double tg = tE * (1 + emd * 0.006 * std::sin (6.283185307179586 * Bb.eP)); Bb.dTL += (tg - Bb.dTL) * 0.0006;
      const double rp = Bb.dw - Bb.dTL, i0 = std::floor (rp), fr_ = rp - i0; const int a = (int) std::fmod (std::fmod (i0, M) + M, M), b = (a + 1) % M; const double yl = dE[(size_t) a] + ((double) dE[(size_t) b] - dE[(size_t) a]) * fr_, yr = dR[(size_t) a] + ((double) dR[(size_t) b] - dR[(size_t) a]) * fr_; auto& z = Bb.ez;
      double fl = yl * (1 - epp) + yr * epp, fr2 = yr * (1 - epp) + yl * epp; z[0] = fl + ehp * (z[0] - fl); z[1] = fr2 + ehp * (z[1] - fr2); fl -= z[0]; fr2 -= z[1]; z[2] += elp * (fl - z[2]); z[3] += elp * (fr2 - z[3]); fl = z[2]; fr2 = z[3];
      const double inl = sE[0][(size_t) n] * Bb.eA, inr = sE[1][(size_t) n] * Bb.eA, ins = epp > 0.5 ? (inl + inr) * 0.5 : 0; double wl = (epp > 0.5 ? ins : inl) + fl * efb, wr = (epp > 0.5 ? 0 : inr) + fr2 * efb; if (efb > 0.85) { wl = std::tanh (wl); wr = std::tanh (wr); }
      dE[(size_t) Bb.dw] = (float) wl; dR[(size_t) Bb.dw] = (float) wr; Bb.dw = (Bb.dw + 1) % M; const double m = (yl + yr) * 0.5, sd = (yl - yr) * 0.5 * ewd; oL = (m + sd) * ert * Bb.eA; oR = (m - sd) * ert * Bb.eA; rvL += oL * erv; rvR += oR * erv; }
    if (Bb.vA > 1e-5) { const double x = (rvL + rvR) * 0.5 * Bb.vA; auto& pd = Bb.pd; pd[(size_t) Bb.pw] = (float) x; int ri = Bb.pw - vpre; if (ri < 0) ri += (int) pd.size(); const double xi = pd[(size_t) ri]; Bb.pw = (Bb.pw + 1) % (int) pd.size();
      const double ax = std::abs (x); Bb.gEnv = ax > Bb.gEnv ? ax : Bb.gEnv * 0.9995; if (ax > 0.02 && ax > Bb.gEnv * 0.5) Bb.gt = vgs; else if (Bb.gt > 0) Bb.gt--;
      double sum = 0; auto& rd = Bb.vz; for (int i = 0; i < 8; i++) { auto& d = Bb.fd[i]; const int w = Bb.fw[i]; int rr = w - (int) fM[i]; if (rr < 0) rr += (int) d.size(); const double y = d[(size_t) rr]; Bb.fl[i] += vdm * (y - Bb.fl[i]); rd[i] = Bb.fl[i] * fG[i]; sum += rd[i]; }
      sum *= 0.25; double wl = 0, wr = 0; for (int i = 0; i < 8; i++) { auto& d = Bb.fd[i]; const double vv = rd[i] - sum + xi * 0.35; d[(size_t) Bb.fw[i]] = (float) vv; Bb.fw[i] = (Bb.fw[i] + 1) % (int) d.size(); if (i & 1) wr += rd[i]; else wl += rd[i]; }
      auto& z = Bb.ez; z[4] = wl + vhp * (z[4] - wl); z[5] = wr + vhp * (z[5] - wr); wl -= z[4]; wr -= z[5]; z[6] += vlp * (wl - z[6]); z[7] += vlp * (wr - z[7]);
      const double gt = Bb.gt > 0 ? 1 : 1 - vgt; Bb.gg += (gt - Bb.gg) * (gt < Bb.gg ? 0.006 : 0.08); oL += z[6] * 0.7 * vrt * Bb.gg; oR += z[7] * 0.7 * vrt * Bb.gg; }
    double l = L[n] + oL, r_ = R[n] + oR;
    if (Bb.cA > 1e-5) { auto& c = Bb.cc; auto& cz = Bb.cz; const double d0 = scA ? ((double) scA[n] + scB[n]) * 0.5 : (l + r_) * 0.5, y = c[0] * d0 + cz[0]; cz[0] = c[1] * d0 - c[3] * y + cz[1]; cz[1] = c[2] * d0 - c[4] * y; const double lv = std::abs (y);
      Bb.cE = lv > Bb.cE ? cat * Bb.cE + (1 - cat) * lv : crl * Bb.cE + (1 - crl) * lv; const double xd = 20 * std::log10 (Bb.cE + 1e-9), o = xd - cth; double gr = 0;
      if (2 * o > ckn) gr = (1 / cra - 1) * o; else if (2 * std::abs (o) <= ckn && ckn > 0) gr = (1 / cra - 1) * (o + ckn / 2) * (o + ckn / 2) / (2 * ckn);
      Bb.cG = gr; const double g = std::pow (10.0, (gr + cmk) / 20), k = Bb.cA * cmx; double cl = l * g, cr2 = r_ * g; if (cdg > 1.01) { cl = std::tanh (cl * cdg + 0.08 * cl * cl * cdg) * cdn * 1.15; cr2 = std::tanh (cr2 * cdg + 0.08 * cr2 * cr2 * cdg) * cdn * 1.15; } l = l * (1 - k) + cl * k; r_ = r_ * (1 - k) + cr2 * k; }
    if (Bb.qA > 1e-5) { auto& c = Bb.qc; auto& z = Bb.qz; double a = ekBqR (c, 0, z, 0, l), b = ekBqR (c, 0, z, 2, r_); a = ekBqR (c, 5, z, 4, a); b = ekBqR (c, 5, z, 6, b); a = ekBqR (c, 10, z, 8, a); b = ekBqR (c, 10, z, 10, b); const double k = Bb.qA; l = l + (a * qo - l) * k; r_ = r_ + (b * qo - r_) * k; }
    if (! (std::abs (l) < 1e4)) { l = 0; r_ = 0; std::fill (Bb.dL.begin(), Bb.dL.end(), 0.f); std::fill (Bb.dR.begin(), Bb.dR.end(), 0.f); for (auto& d : Bb.fd) std::fill (d.begin(), d.end(), 0.f); }
    L[n] = (float) l; R[n] = (float) r_; } }
// orden de la cadena de efectos (módulos que mueve el usuario); si el orden guardado no es válido, el clásico
inline void Engine::fxOrd() { if (P[I::fxord_on] >= 2) { int seen = 0; bool ok2 = true; for (int q = 0; q < 19; q++) { const double v = jround (P[(size_t) (I::fxu1 + q)]); if (! (v >= 0 && v < 19) || ((seen >> (int) v) & 1)) { ok2 = false; break; } seen |= 1 << (int) v; } if (ok2) { for (int q = 0; q < 19; q++) fxU[q] = (int) jround (P[(size_t) (I::fxu1 + q)]); ordOn = 1; return; } } bool ok = P[I::fxord_on] >= 1; if (ok) { int seen = 0; for (int q = 0; q < 8; q++) { const double v = jround (P[(size_t) (I::fxo1 + q)]); if (! (v >= 0 && v < 8) || ((seen >> (int) v) & 1)) { ok = false; break; } seen |= 1 << (int) v; } } ordOn = ok ? 1 : 0;
  if (ok) { int n = 0; for (int q = 0; q < 8; q++) { const int md = (int) jround (P[(size_t) (I::fxo1 + q)]); for (int j = 0; j < FXMOD_N[md]; j++) fxU[n++] = FXMOD[md][j]; } } else for (int q = 0; q < 19; q++) fxU[q] = q; }
inline void Engine::fxPrep (int N, const double* qE_, double ottLo, double ottHi) { FxFrame& f = fp; const int act = fxCalc (P, S, f, qE_, ottLo, ottHi); f.S = S.data(); for (int q = 0; q < 18; q++) f.vwC[q] = vwC[(size_t) q];
  for (int s = 0; s < 8; s++) { int m = 0; for (int k = 0; k < 17; k++) if ((toI32 (P[(size_t) rtpIdx[k]]) >> s) & 1) m |= RTP[k].bits; fxM[(size_t) s] = m & act; }
  fxOrd(); if (! hasExt && ! ordOn) fxM[0] &= FXB::GAT;
  for (int k = 0; k < 9; k++) fR[k] = &f; fxSlots (N);
  if (hasExt) { ekTrk (N); if (! hasDxI) { hasDxI = true; static const char* DK[6] = { "fold", "soft", "rect", "drv", "crush", "decim" }; int q = 0; for (int t = 1; t <= 8; t++) { for (auto k : DK) dxI[q++] = pidx ("dx" + std::to_string (t) + "_" + k); dxI[q++] = pidx ("dv" + std::to_string (t)); } } drx = 1;
    for (int t = 0; t < 8; t++) { const int o = t * 7; for (int j = 0; j < 6; j++) dxA[(size_t) (t * 6 + j)] = S[(size_t) dxI[o + j]]; dvA[(size_t) t] = S[(size_t) dxI[o + 6]]; if (teqD[(size_t) (t * 41)] >= 1) fxM[(size_t) t] |= FXB::TEQ; }
    { if (! hasTfI) { hasTfI = true; static const char* TK[6] = { "on", "type", "slope", "cut", "res", "drv" }; int q = 0; for (int t = 1; t <= 8; t++) for (auto k : TK) tfI[q++] = pidx ("tf" + std::to_string (t) + "_" + k); }
      for (int t = 0; t < 8; t++) { const int o = t * 6; const double on = P[(size_t) tfI[o]]; FxRack* rs[2] = { rk[(size_t) t].get(), t == 4 ? rk[8].get() : nullptr };
        for (FxRack* rkp : rs) { if (! rkp) continue; FxRack& rq = *rkp; if (on >= 1 || rq.tf.enabled > 1e-9) { rq.tf.configure (on, P[(size_t) tfI[o + 1]], P[(size_t) tfI[o + 2]], S[(size_t) tfI[o + 3]], S[(size_t) tfI[o + 4]], S[(size_t) tfI[o + 5]], 1); fxM[(size_t) t] |= FXB::TF; }
          const double tg = 20000 * rcF[(size_t) t]; rq.rfC += (tg - rq.rfC) * 0.6; if (rcF[(size_t) t] < 0.999 || rq.rf.enabled > 1e-9) { rq.rf.configure (rcF[(size_t) t] < 0.999 ? 1 : 0, 0, 0, rq.rfC, 0.15, 0, 1); fxM[(size_t) t] |= FXB::RLP; } } } }
    hsdA = hsdAv.data(); hsN = N; if (S[I::hiss] > 0) { const int M = toI32 (P[I::hstr]); const double amt = S[I::hsdk], sk = 1 - std::exp (-1 / (std::max (1.0, S[I::hssm]) * 0.001 * sr)), se = S[I::hsse]; double st = hsSt;
      for (int n = 0; n < N; n++) { double ev = 0; for (int t = 0; t < 8; t++) if ((M >> t) & 1) { const float* a0 = ext[2 * t]; const float* a1 = ext[2 * t + 1]; if (! a0) continue; const double x = a0[n] < 0 ? -a0[n] : a0[n], y = a1[n] < 0 ? -a1[n] : a1[n]; if (x > ev) ev = x; if (y > ev) ev = y; } st += (ev - st) * (ev > st ? 0.35 : sk); const double q = st * se; hsdAv[(size_t) n] = (float) (1 - amt * (q >= 1 ? 1 : q)); } hsSt = st; } else std::fill (hsdAv.begin(), hsdAv.begin() + N, 1.f); }
  else { drx = 0; hsdT = 1; }
  for (int k = 0; k < 9; k++) rk[(size_t) k]->block (*this, *fR[k]); }
inline void Engine::fxSlots (int N) { const auto& TBs = TB(); int any = 0; for (int k = 0; k < 15; k++) any |= toI32 (P[(size_t) TBs.RTX[1][k]]) | toI32 (P[(size_t) TBs.RTX[2][k]]); if (! any) return;
  auto& ox = otX; auto& vx = vwX; auto& sl_ = slS;
  for (int j = 1; j <= 2; j++) { ox[j] += ((P[(size_t) TBs.SLX[j][13][12]] >= 1 ? 1 : 0) - ox[j]) * 0.004; if (ox[j] < 0.001) ox[j] = 0; vx[j] += S[(size_t) TBs.SLX[j][7][2]] * N / sr; if (vx[j] >= 1) vx[j] -= 1; }
  for (int s = 0; s < 8; s++) { int use = 0, m = 0, xb = 0;
    for (int k = 0; k < 15; k++) { const int a = (toI32 (P[(size_t) TBs.RTX[0][k]]) >> s) & 1, b = (toI32 (P[(size_t) TBs.RTX[1][k]]) >> s) & 1, c = (toI32 (P[(size_t) TBs.RTX[2][k]]) >> s) & 1, j = a ? 0 : b ? 1 : c ? 2 : 0; sl_[k] = (int8_t) j; if (a | b | c) m |= RTP[k].bits; if (j) { use = 1; xb |= RTP[k].bits; } }
    if (! use) continue;
    auto& vp = vP[s]; auto& vs = vS[s]; vp = P; vs = S;
    for (int k = 0; k < 15; k++) if (sl_[k]) { const auto& srcv = TBs.SLX[sl_[k]][(size_t) k]; const auto& dst = TBs.SLX[0][(size_t) k]; for (size_t i = 0; i < dst.size(); i++) { vp[(size_t) dst[i]] = P[(size_t) srcv[i]]; vs[(size_t) dst[i]] = S[(size_t) srcv[i]]; } }
    auto& q = vq[s]; const double op = sl_[13] ? ox[sl_[13]] : otP[0]; q[0] = vs[I::ottmix] * op; q[1] = vs[I::ottdepth]; q[2] = vs[I::ottime]; q[3] = std::pow (10.0, vs[I::ottin] / 20); q[4] = std::pow (10.0, vs[I::ottout] / 20); q[5] = std::pow (10.0, vs[I::ottgl] / 20); q[6] = std::pow (10.0, vs[I::ottgm] / 20); q[7] = std::pow (10.0, vs[I::ottgh] / 20); q[8] = vp[I::ottup] >= 1 ? 1 : 0; q[9] = vp[I::ottdn] >= 1 ? 1 : 0;
    auto& C = vC[s]; if (vs[I::vow] > 0.0005) vowCoef (vs, sl_[7] ? vx[sl_[7]] : vwP, C, sr);
    FxFrame& f = fv[s]; const int act = fxCalc (vp, vs, f, q.data(), vs[I::ottlo], vs[I::otthi]); f.S = vs.data(); for (int z = 0; z < 18; z++) f.vwC[z] = C[(size_t) z];
    int mm = m & act; if (s == 0 && ! hasExt && ! ordOn) mm &= FXB::GAT | xb; fxM[(size_t) s] = mm;
    for (int k = 0; k < 9; k++) if (RKS[k] == s) fR[k] = &f; } }
inline void Engine::arrBlock (int N) { auto& g = arrG; auto& tg = arrT; bool any = false;
  if (P[I::arr_on] >= 1) { static const int BR[4] = { 2, 4, 8, 16 }; const int bars = BR[(int) clamp (toI32 (P[I::arr_bars]), 0, 3)]; const long long sec = (long long) std::floor (beat / (4 * bars)); int m;
    if (toI32 (P[I::arr_form]) == 5) { const long long ln = (long long) clamp (toI32 (P[I::arr_len]), 1, 16); m = toI32 (P[(size_t) IJ ("arr_c", (int) (sec % ln))]) & 31; } else m = arrMask (toI32 (P[I::arr_form]), sec, toI32 (P[I::arr_seed])); arrSec = (double) sec; arrM = m;
    const int en[5] = { I::arr_gr, I::arr_gg, I::arr_ar, I::arr_ch, I::arr_vx }; for (int i = 0; i < 5; i++) tg[(size_t) i] = P[(size_t) en[i]] < 1 ? 1 : ((m >> i) & 1); }
  else { for (int i = 0; i < 5; i++) tg[(size_t) i] = 1; arrSec = -1; arrM = 31; }
  const double fs = S[I::arr_fade] * 240 / bpm * sr, k = 1 - std::exp (-N / std::max (1.0, fs));
  for (int i = 0; i < 5; i++) { const double d = tg[(size_t) i] - g[(size_t) i]; g[(size_t) i] = std::abs (d) < 1e-4 ? tg[(size_t) i] : g[(size_t) i] + d * k; if (g[(size_t) i] != 1) any = true; } arrAny = any; }
} // namespace mg
