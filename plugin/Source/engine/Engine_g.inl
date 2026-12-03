// Engine: EXTERNALS + sidechain (preparación del bloque, paso por muestra y cierre) — traducción directa de la web (xMake).
#pragma once
namespace mg {
inline void Engine::xMake (int N) { XM& x = xm; x.N = N; const auto& TBs = TB();
  x.scIL = scInL; x.scIR = scInR; x.b0sc = beat; x.dBsc = bpm / 60 / sr; bool scOn = false;
  for (int k = 0; k < 9; k++) { int u = 0; for (int t = 0; t < 4; t++) { const double w = S[(size_t) TBs.SCW[t][k]]; scWa[(size_t) (k * 4 + t)] = w; if (w > 0) u = 1; } scUa[(size_t) k] = (uint8_t) u; scDa[(size_t) k] = 1; if (u) scOn = true; }
  x.scKA = 1 - std::exp (-1 / (0.002 * sr)); x.scR0 = 1 - std::exp (-1 / (S[I::sck_rel] * 0.001 * sr)); x.scR1 = 1 - std::exp (-1 / (S[I::scs_rel] * 0.001 * sr)); x.scR2 = 1 - std::exp (-1 / (S[I::sci_rel] * 0.001 * sr));
  x.scBd[0] = toI32 (P[I::scb0]); x.scBd[1] = toI32 (P[I::scb1]); x.scBd[2] = toI32 (P[I::scb2]); static const double SCBK[4] = { 1, 1.4, 2, 3 };
  x.scGt[0] = std::pow (10.0, S[I::sck_sens] / 20) * SCBK[x.scBd[0]]; x.scGt[1] = std::pow (10.0, S[I::scs_sens] / 20) * SCBK[x.scBd[1]]; x.scGt[2] = std::pow (10.0, S[I::sci_sens] / 20) * SCBK[x.scBd[2]]; x.scRt[0] = x.scR0; x.scRt[1] = x.scR1; x.scRt[2] = x.scR2; x.scHH = 1 - std::exp (-TAU * 4000 / sr);
  static const double SCD[5] = { 1, 0.5, 2, 0.25, 4 }; x.scDiv = SCD[(int) clamp (toI32 (P[I::scp_rate]), 0, 4)]; x.scRelS = S[I::scp_rel] * 0.001; x.scLA = 1 - std::exp (-TAU * 120 / sr); x.scHA = 1 - std::exp (-TAU * 900 / sr); x.scLS = 1 - std::exp (-TAU * 7000 / sr); x.scIn = x.scIL != nullptr;
  x.rgOn = false; for (int k = 0; k < 12; k++) { rgDa[(size_t) k] = S[(size_t) IJ ("rg_d", k)]; rgKa[(size_t) k] = 1; if (rgDa[(size_t) k] > 0) x.rgOn = true; } x.rgTun = toI32 (P[I::rg_mode]) == 1; x.rgWv = toI32 (P[I::rg_wave]); x.rgKa = 1 - std::exp (-1 / (S[I::rg_atk] * 0.001 * sr)); x.rgKr = 1 - std::exp (-1 / (S[I::rg_rel] * 0.001 * sr));
  double rgNt = toI32 (P[I::rg_note]); if (P[I::rg_key] >= 1 && chordN > 0) { double lo = 1e9; for (int q = 0; q < chordN; q++) lo = std::min (lo, (double) chord[(size_t) q]); rgNt = rgNt - std::fmod (std::fmod (rgNt, 12) + 12, 12) + std::fmod (std::fmod (jround (lo), 12) + 12, 12); }
  x.rgInc = 440 * std::pow (2.0, (rgNt + S[I::rg_fine] / 100 - 69) / 12) / sr; x.rgDn = 1 / std::tanh (S[I::rg_drv] * 0.5 + 0.0001);
  x.rgSrc = toI32 (P[I::rg_src]); x.rgDrv = S[I::rg_drv]; x.rgFq = S[I::rg_freq]; x.rgFk = 1 - std::exp (-1 / (0.03 * sr)); x.rgDk = std::exp (-1 / (S[I::rg_dec] * 0.001 * sr)); x.rgEv = 0;
  if (x.rgOn) for (int k = 0; k < 8; k++) if (rgDa[(size_t) k] > 0) { scUa[(size_t) k] = 1; scOn = true; }
  x.xsN = std::min (8, toI32 (P[I::sx_n])); std::fill (xgU.begin(), xgU.end(), (uint8_t) 0); x.xOn = false; x.rxAny = false; for (int j = 0; j < 16; j++) { rxPk[(size_t) j] = 0; if (rxL[j]) x.rxAny = true; }
  for (int rr = 0; rr < x.xsN; rr++) { const int b = TBs.SXI[rr]; sxS[(size_t) rr] = (int32_t) clamp (toI32 (P[(size_t) b]), 0, 15); sxA[(size_t) rr] = std::max (1.0, S[(size_t) b + 1] * 0.001 * sr); sxH[(size_t) rr] = S[(size_t) b + 2] * 0.001 * sr; sxR[(size_t) rr] = std::max (1.0, S[(size_t) b + 3] * 0.001 * sr); sxE[(size_t) rr] = std::pow (4.0, S[(size_t) b + 4]); sxU[(size_t) rr] = 0;
    for (int k = 0; k < 12; k++) { const double d = S[(size_t) (b + 5 + k)]; sxD[(size_t) (rr * 12 + k)] = d; if (d > 0) { xgU[(size_t) k] = 1; x.xOn = true; } } }
  for (int k = 0; k < 8; k++) if (xgU[(size_t) k]) { scUa[(size_t) k] = 1; scOn = true; }
  x.dsOn = dsOn != 0; if (x.dsOn) { for (int k = 0; k < 8; k++) if (dsU[(size_t) k]) { scUa[(size_t) k] = 1; scOn = true; } const double k0 = 60 / std::max (20.0, bpm) * sr; for (int c = 0; c < dsN; c++) dsIL[(size_t) c] = 1 / (dsLen[(size_t) c] * k0); dsScIL = 1 / (dsScLen * k0); } xgA = xg.data();
  const int so_ = toI32 (P[I::solo]) > 8 ? 5 : (int) clamp (toI32 (P[I::solo]), 0, 8); x.soK = 1 - std::exp (-1 / (0.006 * sr)); x.soOn = false;
  for (int k = 0; k < 8; k++) { soT[(size_t) k] = so_ > 0 && k != so_ - 1 ? 0 : 1; if (soT[(size_t) k] != 1 || soG[(size_t) k] != 1) { scUa[(size_t) k] = 1; scOn = true; x.soOn = true; } }
  x.fxOn = xgU[8] || xgU[9] || xgU[10] || xgU[11] || (x.dsOn && (dsU[8] || dsU[9] || dsU[10] || dsU[11])) || (rgDa[8] > 0 || rgDa[9] > 0 || rgDa[10] > 0 || rgDa[11] > 0); x.rxKA = 1 - std::exp (-1 / (0.0005 * sr)); x.rxKR = 1 - std::exp (-1 / (0.03 * sr)); std::fill (xg.begin(), xg.end(), 1.0); std::fill (fxG.begin(), fxG.end(), 1.0);
  x.scOn = scOn; }
inline void Engine::xStep (int n) { XM& x = xm; auto& ZT = scT; auto& ZF = scZ; auto& scW = scWa; auto& scD = scDa; auto& scU = scUa; auto& rgD = rgDa; auto& rgK = rgKa;
  if (x.scIn) { const double iL = x.scIL[n], iR = x.scIR[n], xx = (iL + iR) * 0.5;
    for (int t = 0; t < 3; t++) { const size_t z = (size_t) t * 5; double vv, sg; const int bd = x.scBd[t];
      if (bd == 1) { ZF[z] += x.scLA * (xx - ZF[z]); ZF[z + 1] += x.scLA * (ZF[z] - ZF[z + 1]); sg = ZF[z + 1]; vv = std::abs (sg) * x.scGt[t]; }
      else if (bd == 2) { ZF[z + 2] += x.scHA * (xx - ZF[z + 2]); const double h0 = xx - ZF[z + 2]; ZF[z + 3] += x.scHA * (h0 - ZF[z + 3]); const double h1 = h0 - ZF[z + 3]; ZF[z + 4] += x.scLS * (h1 - ZF[z + 4]); sg = ZF[z + 4]; vv = std::abs (sg) * x.scGt[t]; }
      else if (bd == 3) { ZF[z] += x.scHH * (xx - ZF[z]); const double h0 = xx - ZF[z]; ZF[z + 1] += x.scHH * (h0 - ZF[z + 1]); sg = h0 - ZF[z + 1]; vv = std::abs (sg) * x.scGt[t]; }
      else { sg = xx; vv = std::max (std::abs (iL), std::abs (iR)) * x.scGt[t]; }
      scSg[(size_t) t] = sg; ZT[(size_t) t] += (vv > ZT[(size_t) t] ? x.scKA : x.scRt[t]) * (vv - ZT[(size_t) t]); } } else { ZT[0] -= x.scR0 * ZT[0]; ZT[1] -= x.scR1 * ZT[1]; ZT[2] -= x.scR2 * ZT[2]; scSg[0] = 0; scSg[1] = 0; scSg[2] = 0; }
  const double ph = frac ((x.b0sc + n * x.dBsc) / x.scDiv), v3 = std::exp (-ph * x.scDiv * 60 / bpm / x.scRelS); ZT[3] += (v3 > ZT[3] ? x.scKA : 1) * (v3 - ZT[3]);
  if (x.rxAny || x.xsN || x.rgOn) { for (int j = 0; j < 16; j++) { const auto* L_ = rxL[j]; double a = 0; if (L_) { const double xx = ((double) (*L_)[(size_t) n] + (*rxR[j])[(size_t) n]) * 0.5; rxX[(size_t) j] = xx; a = xx < 0 ? -xx : xx; if (a > rxPk[(size_t) j]) rxPk[(size_t) j] = a; } else rxX[(size_t) j] = 0; rxE[(size_t) j] += (a > rxE[(size_t) j] ? x.rxKA : x.rxKR) * (a - rxE[(size_t) j]); }
    for (int rr = 0; rr < x.xsN; rr++) { const size_t q = (size_t) rr; const double fe = rxE[(size_t) sxS[q]]; if (sxArm[q]) { if (fe > 0.02) { sxT[q] = 0; sxArm[q] = 0; } } else if (fe < 0.01) sxArm[q] = 1;
      const double t = sxT[q], A = sxA[q], H = sxH[q]; double u = 0; if (t < A) { const double qq = t / A; u = 1 - (1 - qq) * (1 - qq); } else if (t < A + H) u = 1; else { const double p = (t - A - H) / sxR[q]; u = p < 1 ? std::pow (1 - p, sxE[q]) : 0; } sxT[q] = t + 1; sxCur[q] = u; if (u > sxU[q]) sxU[q] = u; }
    if (x.xOn) for (int k = 0; k < 12; k++) if (xgU[(size_t) k]) { double g = 1; for (int rr = 0; rr < x.xsN; rr++) g *= 1 - sxD[(size_t) (rr * 12 + k)] * sxCur[(size_t) rr]; xg[(size_t) k] = g; } }
  if (x.rgOn) { double c; if (x.rgSrc == 16) { if (ph < rgPp) { rgE = 1; rgF = x.rgFq * 3; } rgF += (x.rgFq - rgF) * x.rgFk; rgPh += rgF / sr; if (rgPh >= 1) rgPh -= 1; rgE *= x.rgDk; x.rgEv = rgE; c = std::tanh (x.rgDrv * std::sin (TAU * rgPh) * x.rgEv); }
    else { const double a = rxX[(size_t) x.rgSrc] < 0 ? -rxX[(size_t) x.rgSrc] : rxX[(size_t) x.rgSrc]; rgEn += (a > rgEn ? x.rgKa : x.rgKr) * (a - rgEn); const double ee = rgEn * 4; x.rgEv = ee > 1 ? 1 : ee;
      if (x.rgTun) { rgOp += x.rgInc; if (rgOp >= 1) rgOp -= 1; const double ph2 = rgOp; const double w = x.rgWv == 0 ? std::sin (TAU * ph2) : x.rgWv == 1 ? 1 - 4 * std::abs (ph2 - 0.5) : x.rgWv == 2 ? (ph2 < 0.5 ? 1 : -1) : 2 * ph2 - 1; c = std::tanh (x.rgDrv * 0.5 * w) * x.rgDn; }
      else c = std::tanh (x.rgDrv * rxX[(size_t) x.rgSrc]); }
    for (int k = 0; k < 12; k++) if (rgD[(size_t) k] > 0) rgK[(size_t) k] = 1 + rgD[(size_t) k] * x.rgEv * (c - 1); } rgPp = ph;
  if (x.dsOn) { auto& DT = dsT; auto& BO = dsBo; auto& BN = dsBn; auto& BI = dsBi; auto& CT = dsCt; auto& CK = dsCk; auto& MX = dsMix; auto& LU = dsL; auto& IL = dsIL; const int nC = dsN; auto& SG = dsSg; auto& SK = dsSmK; auto& SE = dsSe; auto& ST = dsSt; auto& EB = dsEnvB;
    for (int t = 0; t < 8; t++) { const int i = BI[(size_t) t]; if (i < BN[(size_t) t] && BO[(size_t) (t * 8 + i)] <= n) { DT[(size_t) t] = 0; BI[(size_t) t] = i + 1; } }
    for (int k = 0; k < 13; k++) if (dsU[(size_t) k]) xg[(size_t) k] = x.xOn && xgU[(size_t) k] ? xg[(size_t) k] : 1;
    for (int c = 0; c < nC; c++) { const size_t cc = (size_t) c; const double pos = DT[(size_t) CT[cc]] * IL[cc]; const size_t o = cc * 256; double vv; if (SG[cc]) { const double ev = EB[(size_t) (CT[cc] * 1024 + n)], s0 = ST[cc], s1 = s0 + (ev - s0) * (ev > s0 ? 0.35 : SK[cc]); ST[cc] = s1; const double q = s1 * SE[cc]; vv = q >= 1 ? 0 : 1 - q; } else if (pos >= 1) vv = LU[o + 255]; else { const double xx = pos * 255; const int i0 = toI32 (xx); vv = LU[o + (size_t) i0] + ((double) LU[o + (size_t) i0 + 1] - LU[o + (size_t) i0]) * (xx - i0); } const double gk = 1 - MX[cc] * (1 - vv); xg[(size_t) CK[cc]] *= gk > 1e-5 ? gk : 1e-5; }
    for (int t = 0; t < 8; t++) DT[(size_t) t] += 1; }
  if (x.scOn) { const double e0 = ZT[0] > 1 ? 1 : ZT[0], e1 = ZT[1] > 1 ? 1 : ZT[1], e2_ = ZT[2] > 1 ? 1 : ZT[2], e3 = ZT[3] > 1 ? 1 : ZT[3]; for (int k = 0; k < 9; k++) if (scU[(size_t) k]) { const size_t kk = (size_t) k; const double d = scW[kk * 4] * e0 + scW[kk * 4 + 1] * e1 + scW[kk * 4 + 2] * e2_ + scW[kk * 4 + 3] * e3; double g = d >= 1 ? 0 : 1 - d; if (k < 8) { g *= rgK[kk] * xg[kk]; if (x.soOn) { double vv = soG[kk] + (soT[kk] - soG[kk]) * x.soK; if (std::abs (vv - soT[kk]) < 1e-6) vv = soT[kk]; soG[kk] = vv; g *= vv; } } scD[kk] = g; } }
  if (x.fxOn) for (int i = 0; i < 4; i++) fxG[(size_t) i] = xg[(size_t) (8 + i)] * rgK[(size_t) (8 + i)]; }
inline void Engine::xEnd() { XM& x = xm; for (int t = 0; t < 4; t++) scV[(size_t) t] = scT[(size_t) t] > 1 ? 1 : scT[(size_t) t]; rgV = x.rgOn ? x.rgEv : 0; rxPkT = rxPk; sxUT = sxU;
  if (x.scIL) { double m = 0; for (int n = 0; n < x.N; n++) { const double a = std::abs (x.scIL[n]), b = std::abs (x.scIR[n]); if (a > m) m = a; if (b > m) m = b; } scInPk = m; } else scInPk = -1; }
} // namespace mg
