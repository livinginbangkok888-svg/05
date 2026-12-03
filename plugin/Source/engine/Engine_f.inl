// Engine: delay 2, LFO de envíos, limpieza de colas y parámetros del rack (fxCalc) — traducción directa de la web.
#pragma once
namespace mg {
inline void Engine::d2Clear() { if (! d2B.empty()) std::fill (d2B.begin(), d2B.end(), 0.f); std::fill (d2lp.begin(), d2lp.end(), 0.0); std::fill (d2hp.begin(), d2hp.end(), 0.0); std::fill (d2bs.begin(), d2bs.end(), 0.0); std::fill (d2xs.begin(), d2xs.end(), 0.0); }
inline void Engine::d2Setup (double stepBase, int mode) { auto& Tt = d2t; const double mx = D2N - 2048;
  d2kq = 1.0 / 5; d2hc = 1 - std::exp (-TAU * clamp (S[I::d2lc], 20, 2000) / sr);
  if (mode == 0) { const double tb[3] = { P[I::d2tlo], P[I::d2tmid], P[I::d2thi] }, fbv[3] = { S[I::d2flo], S[I::d2fmid], S[I::d2fhi] }, lv[3] = { S[I::d2glo], S[I::d2gmid], S[I::d2ghi] };
    for (int b = 0; b < 3; b++) { const double t = std::min (mx, DLYDIV[toI32 (tb[b])] * stepBase); for (int c = 0; c < 2; c++) { const size_t i = (size_t) (b * 2 + c); Tt[i] = t; d2fbk[i] = clamp (fbv[b], 0, 1.05); d2lv[i] = lv[b]; d2pL[i] = c ? 0 : 1; d2pR[i] = c ? 1 : 0; } }
    const double xl = std::min (S[I::d2xlo], S[I::d2xhi] * 0.8); d2aL = 1 - std::exp (-TAU * xl / sr); d2aH = 1 - std::exp (-TAU * std::min (S[I::d2xhi], sr * 0.4) / sr); return; }
  auto& ntt = d2nt; auto& rkk = d2rk; int M = 0, any = 0;
  for (int i = 0; i < NV; i++) if (v[(size_t) i].note >= 0) any = 1;
  for (int i = 0; i < NV; i++) { const double no = any ? v[(size_t) i].note : (i < chordN ? (double) chord[(size_t) i] : -1); ntt[(size_t) i] = no >= 0 ? no : -1; if (ntt[(size_t) i] >= 0) M++; }
  for (int i = 0; i < NV; i++) { if (ntt[(size_t) i] < 0) { rkk[(size_t) i] = -1; continue; } int rr = 0; for (int j = 0; j < NV; j++) if (ntt[(size_t) j] >= 0 && (ntt[(size_t) j] < ntt[(size_t) i] || (ntt[(size_t) j] == ntt[(size_t) i] && j < i))) rr++; rkk[(size_t) i] = rr; }
  const int ord = toI32 (P[I::d2ord]); const double base = DLYDIV[toI32 (P[I::d2div])] * stepBase, spr = S[I::d2spr], wid = S[I::d2wid], k = d2kq; auto& bc = d2bc;
  auto hsh = [] (double no) { return (double) ((uint32_t) imul (toI32 (no) * 7 + 3, toI32 (2654435761.0)) % 9973u); };
  for (int i = 0; i < NV; i++) { const auto& vcc = vc[(size_t) i]; const size_t ii = (size_t) i; d2fbk[ii] = clamp (vcc[33] / 100.0, 0, 1.05); d2lv[ii] = clamp (vcc[34] / 100.0, 0, 1.5); d2sd[ii] = clamp (vcc[31] / 100.0, 0, 1);
    if (rkk[ii] < 0) { Tt[ii] = d2c[ii]; bc[ii * 3] = 0; d2pL[ii] = d2pR[ii] = d2lv[ii]; continue; }
    double tr = rkk[ii]; if (ord == 1) tr = M - 1 - rkk[ii]; else if (ord == 2) { const double h = hsh (ntt[ii]); tr = 0; for (int j = 0; j < NV; j++) if (ntt[(size_t) j] >= 0 && j != i) { const double hj = hsh (ntt[(size_t) j]); if (hj < h || (hj == h && j < i)) tr++; } }
    Tt[ii] = std::min (mx, vcc[32] >= 0 ? DLYDIV[(int) clamp (toI32 (vcc[32]), 0, 16)] * stepBase : base * (1 + spr * tr));
    const double ps_ = M > 1 ? ((double) rkk[ii] / (M - 1) * 2 - 1) * wid : 0, a = (ps_ + 1) * PI / 4; d2pL[ii] = std::cos (a) * std::sqrt (2.0) * d2lv[ii]; d2pR[ii] = std::sin (a) * std::sqrt (2.0) * d2lv[ii];
    const double f = std::min (mtof (ntt[ii]), sr * 0.45), g = std::tan (PI * f / sr), a1 = 1 / (1 + g * (g + k)); bc[ii * 3] = a1; bc[ii * 3 + 1] = g * a1; bc[ii * 3 + 2] = g * g * a1; } }
inline double Engine::d2rd (int i, double tc) { const size_t ii = (size_t) i; d2c[ii] += (d2t[ii] - d2c[ii]) * 0.00004; const double c = d2c[ii], rp = d2w - c + D2N; const int ri = toI32 (rp); const double f = rp - ri; const size_t o = ii * D2N; const double a = d2B[o + (size_t) (ri & D2M)];
  const double y = a + (d2B[o + (size_t) ((ri + 1) & D2M)] - a) * f; d2lp[ii] += tc * (y - d2lp[ii]); const double lp = d2lp[ii]; d2hp[ii] += d2hc * (lp - d2hp[ii]); return lp - d2hp[ii]; }
inline void Engine::d2Mb (double inL, double inR, double tc, double pp, double dT) { const int w = d2w; auto& X = d2xs; const double aL = d2aL, aH = d2aH; auto& bl = d2tmp; double oL = 0, oR = 0;
  for (int c = 0; c < 2; c++) { const double x = c ? inR : inL; const size_t o = (size_t) c * 4; X[o] += aL * (x - X[o]); X[o + 1] += aL * (X[o] - X[o + 1]); X[o + 2] += aH * (x - X[o + 2]); X[o + 3] += aH * (X[o + 2] - X[o + 3]); const double lo = X[o + 1], hi = x - X[o + 3]; bl[(size_t) c * 3] = lo; bl[(size_t) c * 3 + 1] = x - lo - hi; bl[(size_t) c * 3 + 2] = hi; }
  for (int b = 0; b < 3; b++) { const int iL = b * 2, iR = iL + 1; const double yL = d2rd (iL, tc), yR = d2rd (iR, tc), fbv = d2fbk[(size_t) iL], xL = bl[(size_t) b], xR = bl[(size_t) (3 + b)], mi = (xL + xR) * 0.5;
    d2B[(size_t) iL * D2N + (size_t) w] = (float) ((xL * (1 - pp) + mi * pp + std::tanh (yR * fbv)) * dT); d2B[(size_t) iR * D2N + (size_t) w] = (float) ((xR * (1 - pp) + std::tanh (yL * fbv)) * dT); oL += yL * d2lv[(size_t) iL]; oR += yR * d2lv[(size_t) iR]; }
  d2w = (w + 1) & D2M; d2oL = oL; d2oR = oR; }
inline void Engine::d2Ch (double bpIn, int n, double tc, double dT, double vIn) { const int w = d2w; auto& bc = d2bc; auto& bs = d2bs; const double kq = d2kq; double oL = 0, oR = 0;
  for (int i = 0; i < NV; i++) { const size_t ii = (size_t) i; const double y = d2rd (i, tc); double x = 0; const double a1 = bc[ii * 3];
    if (a1 > 0) { const double a2 = bc[ii * 3 + 1], a3 = bc[ii * 3 + 2]; const size_t k = ii * 2; const double v3 = bpIn - bs[k + 1], v1 = a1 * bs[k] + a2 * v3, v2 = bs[k + 1] + a2 * bs[k] + a3 * v3; bs[k] = 2 * v1 - bs[k]; bs[k + 1] = 2 * v2 - bs[k + 1]; x = v1 * kq * 1.5; }
    if (vIn != 0) x += d2V[ii * 128 + (size_t) n] * vIn;
    d2B[ii * D2N + (size_t) w] = (float) ((x * d2sd[ii] + std::tanh (y * d2fbk[ii])) * dT); oL += y * d2pL[ii]; oR += y * d2pR[ii]; }
  d2w = (w + 1) & D2M; d2oL = oL; d2oR = oR; }
inline void Engine::slSetup (int k) { auto& s = sl[k]; const std::string p = "dl" + std::to_string (k + 1) + "l"; auto J = [&] (const char* q) { return pidx (p + q); }; const int sy = toI32 (P[(size_t) J ("sy")]); const bool on = P[(size_t) J ("on")] >= 1;
  s.on = on; s.dry = on && P[(size_t) J ("dr")] >= 1; s.shp = toI32 (P[(size_t) J ("sh")]); s.wd = S[(size_t) J ("wd")]; s.dep = S[(size_t) J ("dp")]; s.k = 1 - std::exp (-1 / (0.0025 * sr));
  if (sy < 8) { s.inc = bpm / 60 / SYNCB[sy] / sr; const double t = frac (beat / SYNCB[sy]); if (t < s.ph - 0.5) s.sh = slR.next(); s.ph = t; } else s.inc = S[(size_t) J ("hz")] / sr; }
inline void Engine::setSlTab (int k, const VD& a, bool gl) { if (k < 0 || k > 1) return; auto& s = sl[k]; for (int q = 0; q < 64; q++) s.tab[q] = (float) clamp ((size_t) q < a.size() && std::isfinite (a[(size_t) q]) ? a[(size_t) q] : 0, 0, 1); s.gl = gl ? 1 : 0; }
inline void Engine::slStep (SlState& s) { double ph = s.ph + s.inc; if (ph >= 1) { ph -= std::floor (ph); s.sh = slR.next(); } s.ph = ph; double t = 1;
  if (s.on) { const double x = ph * 64; const int i0 = toI32 (x); const auto& tb = s.tab; const double a = tb[i0 & 63], u = s.gl ? a + (tb[(i0 + 1) & 63] - a) * (x - i0) : a; t = 1 - s.dep * (1 - u); }
  s.g += (t - s.g) * s.k; s.gd += ((s.dry ? t : 1) - s.gd) * s.k; }
inline void Engine::clearWet (int m) {
  if (m & 8) { for (int c = 0; c < 2; c++) { std::fill (blB[c].begin(), blB[c].end(), 0.f); blLp[(size_t) c] = 0; } for (int k = 0; k < 8; k++) std::fill (blA[(size_t) k].begin(), blA[(size_t) k].end(), 0.f); }
  if (m & 1) { std::fill (g1.rbL.begin(), g1.rbL.end(), 0.f); std::fill (g1.rbR.begin(), g1.rbR.end(), 0.f); std::fill (g1.ov.begin(), g1.ov.end(), 0.f); std::fill (std::begin (g1.act), std::end (g1.act), (uint8_t) 0); }
  if (m & 2) { std::fill (dbL.begin(), dbL.end(), 0.f); std::fill (dbR.begin(), dbR.end(), 0.f); dlpL = dlpR = dhpL = dhpR = 0; }
  if (m & 4) { std::fill (pdL.begin(), pdL.end(), 0.f); std::fill (pdR.begin(), pdR.end(), 0.f); for (int i = 0; i < 16; i++) { std::fill (fb[(size_t) i].begin(), fb[(size_t) i].end(), 0.f); std::fill (fap[(size_t) i].begin(), fap[(size_t) i].end(), 0.f); } for (int i = 0; i < 8; i++) std::fill (apB[(size_t) i].begin(), apB[(size_t) i].end(), 0.f); std::fill (wcL.begin(), wcL.end(), 0.f); std::fill (wcR.begin(), wcR.end(), 0.f); std::fill (flp.begin(), flp.end(), 0.f); std::fill (fhp.begin(), fhp.end(), 0.f); } }
inline int Engine::fxCalc (const VD& P_, const VD& S_, FxFrame& f, const double* qE_, double ottLo, double ottHi) {
  f.eq[0] = S_[I::eqfl]; f.eq[1] = S_[I::eqfm]; f.eq[2] = S_[I::eqfh]; f.eq[3] = S_[I::eql]; f.eq[4] = S_[I::eqm]; f.eq[5] = S_[I::eqh]; const bool eqOn = std::abs (S_[I::eql]) + std::abs (S_[I::eqm]) + std::abs (S_[I::eqh]) > 1e-6;
  f.tLP = std::min (sr * 0.49, 20000 * std::pow (std::max (20.0, S_[I::aflo]) / 20000, sAF)); f.tHP = 20 * std::pow (std::max (20.0, S_[I::afhi]) / 20, sAF);
  f.dspT = P_[I::dspon] >= 1 ? 1 : 0; f.fold = std::max (1.0, S_[I::fold] * std::pow (2.0, md[11] * 1.5));
  f.phOn = P_[I::phon] >= 1; f.flOn = P_[I::flon] >= 1; f.phsy = toI32 (P_[I::phsync]); f.flsy = toI32 (P_[I::flsync]); f.phR = f.phsy < 8 ? bpm / 60 / SYNCB[f.phsy] : S_[I::phhz]; f.flR = f.flsy < 8 ? bpm / 60 / SYNCB[f.flsy] : S_[I::flhz];
  f.cWidth = clamp (S_[I::mwidth], 0, 2); { const int dhM_ = dhCoef (S_.data(), sr, f.dhK); f.dAm = dhM_ & 1; f.hAm = (dhM_ & 2) ? 1 : 0; } f.chM = S_[I::chorus]; f.chD = 0.004 * sr * S_[I::chorus]; f.cinc = 0.31 / sr; f.vwM = S_[I::vow];
  f.wLo = S_[I::swlo]; f.wMid = S_[I::swmid]; f.wHi = S_[I::swhi]; f.wPh = S_[I::swph]; f.wAL = 1 - std::exp (-TAU * 160 / sr); f.wAH = 1 - std::exp (-TAU * 2400 / sr); const bool wOn = std::abs (f.wLo - 1) + std::abs (f.wMid - 1) + std::abs (f.wHi - 1) + std::abs (f.wPh) > 0.001;
  const double bv = S_[I::blur]; f.blurM = std::min (1.0, bv * 1.25); f.blFb = 0.45 + 0.53 * bv; f.blIn = std::sqrt (1 - f.blFb * f.blFb); f.blDamp = 1 - std::exp (-TAU * (9000 - 5500 * bv) / sr);
  f.lcA = 1 - std::exp (-TAU * S_[I::lowcut] / sr); f.hiss = S_[I::hiss] * 0.12; const bool lof = S_[I::lfsr] < 47000 || S_[I::lfbit] < 15.9; f.srr = std::min (1.0, S_[I::lfsr] / sr); f.qz = std::pow (2.0, S_[I::lfbit] - 1); f.lfmix = S_[I::lfmix];
  f.gsy = toI32 (P_[I::gatesync]); f.gInc = f.gsy < 8 ? bpm / 60 / SYNCB[f.gsy] / sr : S_[I::grate] / sr; f.gwid = S_[I::gwid]; f.gK = 1 - std::exp (-1 / (0.003 * sr)); f.qE = qE_; f.ottLo = ottLo; f.ottHi = ottHi;
  int act = (eqOn ? FXB::EQ : 0) | (f.dspT != 0 ? FXB::DSP : 0) | (f.phOn ? FXB::PH : 0) | (f.flOn ? FXB::FL : 0) | (f.cWidth != 1 ? FXB::WID : 0) | (wOn ? FXB::BW : 0) | (f.dAm > 0 ? FXB::DRV : 0) | (f.hAm > 0 ? FXB::HYP : 0) | (f.chM > 0.0005 ? FXB::CHO : 0) | (f.vwM > 0.0005 ? FXB::VOW : 0) | (f.blurM > 0.002 ? FXB::BLR : 0) | (S_[I::lowcut] > 21 ? FXB::LC : 0) | (f.hiss > 0 ? FXB::HIS : 0) | (lof ? FXB::LOF : 0) | FXB::GAT | (qE_[0] > 0.001 ? FXB::OTT : 0) | (S_[I::exmix] > 0.001 ? FXB::EXP : 0) | (P_[I::dmo_on] >= 1 && S_[I::dmo_mix] > 0.001 ? FXB::DMO : 0);
  if (P_[I::fon_eq] < 1) act &= ~FXB::EQ; if (P_[I::fon_drv] < 1) act &= ~FXB::DRV; if (P_[I::fon_hyp] < 1) act &= ~FXB::HYP; if (P_[I::fon_vow] < 1) act &= ~FXB::VOW; if (P_[I::fon_cho] < 1) act &= ~FXB::CHO; if (P_[I::fon_blr] < 1) act &= ~FXB::BLR; if (P_[I::fon_lof] < 1) act &= ~FXB::LOF; if (P_[I::fon_lc] < 1) act &= ~FXB::LC; if (P_[I::fon_his] < 1) act &= ~FXB::HIS; if (P_[I::fon_gat] < 1) act &= ~FXB::GAT; if (P_[I::fon_wid] < 1) act &= ~(FXB::WID | FXB::BW); if (P_[I::fon_exp] < 1) act &= ~FXB::EXP;
  return act; }
} // namespace mg
