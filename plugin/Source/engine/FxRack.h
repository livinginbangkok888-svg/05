// RACK DE INSERCIÓN UNIVERSAL (mismos efectos del pad, estado propio por fuente) — traducción directa de la web.
#pragma once
#include "Fx2.h"
#include "DsHy.h"
#include <memory>
namespace mg {
// parámetros compartidos del rack (los calcula el motor una vez por bloque: fxCalc)
struct FxFrame { double dhK[24] {}; double hAm = 0; const double* S = nullptr; double eq[6] {}; double tLP = 20000, tHP = 20, dspT = 0, fold = 1; bool phOn = false, flOn = false; int phsy = 8, flsy = 8, gsy = 8; double phR = 0, flR = 0, cWidth = 1, drv = 1, dnrm = 1, dAm = 0, chM = 0, chD = 0, cinc = 0, vwM = 0;
  double wLo = 1, wMid = 1, wHi = 1, wPh = 0, wAL = 0, wAH = 0, blurM = 0, blFb = 0, blIn = 0, blDamp = 0, lcA = 0, hiss = 0, srr = 1, qz = 1, lfmix = 0, gInc = 0, gwid = 0, gK = 0; const double* qE = nullptr; double ottLo = 0, ottHi = 0, vwC[18] {}; };
struct FxRack {
  double sr; Rng nz; FxCh fx[2]; double t = 0, dspG = 0, lpF, hpF = 20, phP = 0, phF = 0, mixP = 0, mixF = 0, depP = 0, depF = 0, fbP = 0, fbF = 0, fxt = 0, sWidth = 1;
  std::vector<float> chL, chR; int cw = 0; double cp = 0, vwZ[12] {}, w1[2] {}, w2[2] {}; std::vector<float> blB[2]; int blI[2] {}; float blLp[2] {}; std::vector<float> blA[8]; int blAI[8] {};
  double lcL = 0, lcR = 0, hn = 0, hold = 1, hL = 0, hR = 0; EQ3 eqL, eqR; double gph = 0, gg = 1; Ott ott; double oL = 0, oR = 0, iL = 0, iR = 0; int ix = 0; double e8c[40] {}; int8_t e8k[8] {}; double e8s[128] {}; double e8v = -1, hd = 1; int hsi = 0; RFilter tf, rf; double rfC = 20000;
  std::unique_ptr<DsHy> dh;
  std::vector<float> mBL, mBR; int mW = 0; double mApL[4] {}, mApR[4] {}, mFL = 0, mFR = 0; int mK = 0; double mA = 0, mB = 0, mDL = 1, mDR = 1, mPh = 0, mInc = 0; int mT = 0; double mDep = 0, mFbk = 0, mMx = 0; std::vector<float> flD; int flW = 0; std::vector<float> exB; int exW = 0; double exLp = 0, exA = 0;
  FxRack (double s, double seed) : sr (s), nz (seed), lpF (std::min (20000.0, s * 0.49)), ott (s), tf (s), rf (s) { chL.assign (4096, 0.f); chR.assign (4096, 0.f); blB[0].assign (8192, 0.f); blB[1].assign (8192, 0.f); for (int c = 0; c < 2; c++) for (int k = 0; k < 4; k++) blA[c * 4 + k].assign ((size_t) BLL[c][k], 0.f); flD.assign (4096, 0.f); exB.assign (8192, 0.f); }
  void clear() { fx[0] = FxCh(); fx[1] = FxCh(); dspG = 0; mixP = 0; mixF = 0; std::fill (chL.begin(), chL.end(), 0.f); std::fill (chR.begin(), chR.end(), 0.f); for (auto& z : vwZ) z = 0; w1[0] = w1[1] = w2[0] = w2[1] = 0; for (int c = 0; c < 2; c++) { std::fill (blB[c].begin(), blB[c].end(), 0.f); blLp[c] = 0; } for (auto& a : blA) std::fill (a.begin(), a.end(), 0.f);
    lcL = 0; lcR = 0; hn = 0; hL = 0; hR = 0; gg = 1; ott.clear(); eqL = EQ3(); eqR = EQ3(); }
  bool busy() const { return dspG > 0.0005 || mixP > 1e-4 || mixF > 1e-4; }
  template <class E> void block (E& e, const FxFrame& f) { if (e.drx && e8v != e.teqV) { e8v = e.teqV; const auto& D = e.teqD; const int o = ix * 41; for (int b = 0; b < 8; b++) { const int q = o + 1 + b * 5; if (D[o] >= 1 && D[q] >= 1) { const int ty = toI32 (D[q + 1]); e8k[b] = ty == 1 || ty == 7 ? 2 : 1; eq8C (ty, D[q + 2], D[q + 3], D[q + 4], sr, e8c, b * 5); } else e8k[b] = 0; } }
    if (f.S) exA = 1 - std::exp (-TAU * f.S[I::exlo] / sr); hsi = 0;
    if (e.P[I::dmo_on] >= 1) { const auto& P_ = e.P; const auto& S_ = e.S; mT = (int) clamp (toI32 (P_[I::dmo_type]), 0, 2); mDep = S_[I::dmo_depth]; mFbk = S_[I::dmo_fb]; mMx = S_[I::dmo_mix]; const int cyc = GDMR[(int) clamp (toI32 (P_[I::dmo_rate]), 0, 6)]; if (cyc > 0) { const double ph = e.beat / cyc; mPh = ph - std::floor (ph); mInc = e.bpm / 60 / sr / cyc; } else mInc = 0.3 / sr; }
    if (f.phsy < 8) phP = frac (e.beat / SYNCB[f.phsy]); if (f.flsy < 8) phF = frac (e.beat / SYNCB[f.flsy]); if (f.gsy < 8) gph = frac (e.beat / SYNCB[f.gsy]);
    eqL.update (f.eq[0], f.eq[1], f.eq[2], f.eq[3], f.eq[4], f.eq[5], sr); eqR.update (f.eq[0], f.eq[1], f.eq[2], f.eq[3], f.eq[4], f.eq[5], sr); }
  template <class E> void effect (E& e, const double* S, FxCh& s, const FxFrame& f) { double x = s.inp; const double fold = f.fold, xin = x; const double* dx = e.drx ? e.dxA.data() : nullptr; const int o6 = ix * 6;
    if (fold > 1) { const double y = std::sin (x * fold * PI / 2); x = dx ? x + (y - x) * dx[o6] : y; }
    const double rect = S[I::rect]; if (rect > 0) { const double y = x * (1 - rect) + std::abs (x) * rect; x = dx ? x + (y - x) * dx[o6 + 2] : y; }
    const int xr = toI32 (S[I::xor_]); if (xr > 0) x = (toI32 (std::floor ((x + 1) * 127)) ^ xr) / 127.0 - 1;
    const double dith = S[I::dith]; if (dith > 0) x += (nz.next() - 0.5) * dith;
    const double cr = S[I::crush]; if (cr < 16) { const double n = std::pow (2.0, cr), y = jround (x * n) / n; x = dx ? x + (y - x) * dx[o6 + 4] : y; }
    const double reso = S[I::reso]; if (reso > 0) { const double ff = 0.05 + reso * 0.4, q = 0.9 + reso * 0.09; s.f1 += ff * (x - s.f1 + q * (s.f1 - s.f2)); s.f2 += ff * (s.f1 - s.f2); x = s.f2; }
    const double soft = S[I::soft]; if (soft > 0) { s.smooth = x * (1 - soft) + s.smooth * soft; x = dx ? x + (s.smooth - x) * dx[o6 + 1] : s.smooth; }
    const double mosh = S[I::mosh]; if (mosh > 0) { if (! s.active && nz.next() < mosh * 0.001) { s.active = 1; s.remain = std::floor (nz.next() * 4000) + 100; s.idx = 0; }
      if (s.active) { if (s.remain > 0) { if (s.remain > 3000) s.stutter[(size_t) s.idx] = (float) x; else x = s.stutter[(size_t) s.idx]; s.idx = (s.idx + 1) & 4095; s.remain--; } else s.active = 0; } }
    bool take; if (S[I::dech] > 0) { s.dph = s.dph + S[I::dech] / sr; if (s.dph >= 1) { s.dph -= std::floor (s.dph); take = true; } else take = false; } else take = std::fmod (t, (double) std::max (1, toI32 (S[I::decim]))) == 0;
    if (take) s.prev = x; x = dx ? x + (s.prev - x) * dx[o6 + 5] : s.prev;
    if (S[I::afint] > 0) { s.lp.tick (x); s.hp.tick (s.lp.y1); x = s.hp.y1; }
    { const double y = x * S[I::drv]; x = dx ? x + (y - x) * dx[o6 + 3] : y; } if (! (x > -1e9 && x < 1e9)) x = 0;
    const double dc = x - s.last + e.dcC * s.dc; s.last = x; s.dc = dc;
    if (S[I::dspag] < 0.5) { s.ag = 1; s.out = dc; return; }
    s.ei += (xin * xin - s.ei) * e.agK; s.eo += (dc * dc - s.eo) * e.agK; const double tg = s.eo > 1e-9 && s.eo > s.ei * 2.512 ? std::sqrt (s.ei * 2.512 / s.eo) : 1; s.ag += (tg - s.ag) * (tg < s.ag ? 0.05 : 0.0008); s.out = dc * s.ag; }
  template <class E> void run (E& e, int m, const FxFrame& f) { double l = iL, r = iR; const double* S = f.S; FxCh& f0 = fx[0]; FxCh& f1 = fx[1];
    lpF += (f.tLP - lpF) * 0.005; hpF += (f.tHP - hpF) * 0.005;
    if ((toI32 (t) & 7) == 0) { f0.lp.lowpass (lpF, sr, 0.5); f0.hp.highpass (hpF, sr, 0.5); f1.lp.lowpass (lpF, sr, 0.5); f1.hp.highpass (hpF, sr, 0.5); }
    const int* U = e.fxU; // orden de la cadena (por defecto el clásico 0..18)
    for (int q = 0; q < 19; q++) switch (U[q]) {
    case 0: {
    if (m & FXB::EQ) { eqL.run (l); eqR.run (r); l = eqL.y; r = eqR.y; }
    break; }
    case 1: {
    dspG += (((m & FXB::DSP) ? f.dspT : 0) - dspG) * 0.002; if (dspG > 0.0005) { f0.inp = l; f1.inp = r; effect (e, S, f0, f); effect (e, S, f1, f); const double efl = f0.out, efr = f1.out; l += (efl - l) * dspG; r += (efr - r) * dspG; }
    break; }
    case 2: {
    if ((m & (FXB::PH | FXB::FL)) || mixP > 1e-4 || mixF > 1e-4) { const double k25 = e.sc25;
      mixP += ((f.phOn && (m & FXB::PH) ? S[I::phmix] : 0) - mixP) * k25; mixF += ((f.flOn && (m & FXB::FL) ? S[I::flmix] : 0) - mixF) * k25; depP += (S[I::phdep] - depP) * k25; depF += (S[I::fldep] - depF) * k25; fbP += (S[I::phfb] * 0.65 - fbP) * k25; fbF += (S[I::flfb] * 0.72 - fbF) * k25;
      phP = frac (phP + f.phR / sr); phF = frac (phF + f.flR / sr);
      for (int j = 0; j < 2; j++) { FxCh& c = j ? f1 : f0; const double input = j ? r : l;
        if ((toI32 (fxt) & 31) == 0) { const double sweep = std::sin ((phP + (j ? 0.25 : 0)) * TAU), fq = 850 * std::pow (2.0, sweep * 1.7 * depP), tn = std::tan (PI * std::min (sr * 0.45, fq) / sr); c.ap = (tn - 1) / (tn + 1); }
        double x = input + c.lastP * fbP, w = x; for (int q = 0; q < 6; q++) { const double y = c.ap * w + c.px[q] - c.ap * c.py[q]; c.px[q] = w; c.py[q] = y; w = y; } c.lastP = w; w *= 1 - fbP * 0.55; x = input * (1 - mixP * 0.5) + w * mixP * 0.5;
        const double sw = 0.5 + 0.5 * std::sin ((phF + (j ? S[I::flsp] : 0)) * TAU), dl = (0.0006 + 0.005 * depF * sw) * sr, rd = c.fw - dl + 4096; const int ri = toI32 (rd); const double fr = rd - ri, echo = c.fdl[(size_t) (ri & 4095)] * (1 - fr) + c.fdl[(size_t) ((ri + 1) & 4095)] * fr;
        c.fdl[(size_t) c.fw] = (float) (x + echo * fbF); c.fw = (c.fw + 1) & 4095; const double res = x * (1 - mixF * 0.5) + echo * mixF * 0.5; if (j) r = res; else l = res; }
      if (mixF > 1e-4) { const double dS = S[I::fldl] * 0.001 * sr; const int w = flW; flD[(size_t) w] = (float) r; flW = (w + 1) & 4095; if (dS >= 0.5) { const double rd = w - dS + 4096; const int ri = toI32 (rd); const double fr = rd - ri, y = flD[(size_t) (ri & 4095)] * (1 - fr) + flD[(size_t) ((ri + 1) & 4095)] * fr; r += (y - r) * std::min (1.0, mixF * 2); } }
      fxt++; }
    break; }
    case 3: {
    if (m & FXB::DMO) { if (mBL.empty()) { mBL.assign (2048, 0.f); mBR.assign (2048, 0.f); } const double mL = l, mR = r;
      if ((mK++ & 7) == 0) { mPh += mInc * 8; mPh -= std::floor (mPh); const double lL = 0.5 - 0.5 * std::cos (TAU * mPh), lR = 0.5 - 0.5 * std::cos (TAU * (mPh + 0.25)), dp = mDep;
        if (mT == 1) { const double fL = 160 * std::pow (2.0, lL * dp * 5), fR = 160 * std::pow (2.0, lR * dp * 5), tL = std::tan (PI * std::min (0.45 * sr, fL) / sr), tR = std::tan (PI * std::min (0.45 * sr, fR) / sr); mA = (tL - 1) / (tL + 1); mB = (tR - 1) / (tR + 1); }
        else if (mT == 0) { mDL = (0.00025 + dp * 0.0055 * lL) * sr + 1; mDR = (0.00025 + dp * 0.0055 * lR) * sr + 1; } else { mDL = (0.007 + dp * 0.008 * lL) * sr; mDR = (0.007 + dp * 0.008 * lR) * sr; } }
      double yL, yR; if (mT == 1) { double xL = mL + mFL * mFbk, xR = mR + mFR * mFbk; const double aL = mA, aR = mB; for (int k = 0; k < 4; k++) { const double y1 = aL * xL + mApL[k]; mApL[k] = xL - aL * y1; xL = y1; const double y2 = aR * xR + mApR[k]; mApR[k] = xR - aR * y2; xR = y2; } mFL = std::tanh (xL); mFR = std::tanh (xR); yL = (mL + xL) * 0.7; yR = (mR + xR) * 0.7; }
      else { const int M = 2047, w = mW; const double rl = w - mDL, rr = w - mDR; const int il = (int) std::floor (rl), ir = (int) std::floor (rr); const double fl = rl - il, fr = rr - ir;
        const double dl = mBL[(size_t) (il & M)] + ((double) mBL[(size_t) ((il + 1) & M)] - mBL[(size_t) (il & M)]) * fl, dr = mBR[(size_t) (ir & M)] + ((double) mBR[(size_t) ((ir + 1) & M)] - mBR[(size_t) (ir & M)]) * fr, fb = mT == 0 ? mFbk : mFbk * 0.25;
        mBL[(size_t) w] = (float) (mL + std::tanh (dl * fb)); mBR[(size_t) w] = (float) (mR + std::tanh (dr * fb)); mW = (w + 1) & M; yL = (mL + dl) * 0.7; yR = (mR + dr) * 0.7; }
      const double wM = mMx; l = mL * (1 - wM) + yL * wM; r = mR * (1 - wM) + yR * wM; }
    break; }
    case 4: {
    if (m & FXB::WID) { sWidth += (f.cWidth - sWidth) * e.sc; const double mid = (l + r) * 0.5, side = (l - r) * 0.5 * sWidth, nrm = std::max (1.0, sWidth); l = (mid + side) / nrm; r = (mid - side) / nrm; }
    break; }
    case 5: {
    if (m & FXB::DRV) { if (! dh) dh = std::make_unique<DsHy> (sr, 7 + ix * 131); dh->tick (f.dhK, l, r, e.drx ? e.dvA[ix] : 1); l = dh->oL; r = dh->oR; }
    break; }
    case 6: {
    if (m & FXB::HYP) { if (! dh) dh = std::make_unique<DsHy> (sr, 7 + ix * 131); dh->tickH (f.dhK, l, r, 1); l = dh->oL; r = dh->oR; }
    break; }
    case 7: {
    if (m & FXB::EXP) { const int w = exW; const double dS = S[I::exdl] * 0.001 * sr, rd = w - dS + 4096; const int ri = toI32 (rd); const double fr = rd - ri; exB[(size_t) w] = (float) l; exB[(size_t) (4096 + w)] = (float) r; double L2 = l, R2 = r;
      if (dS >= 0.5) { if (S[I::exsd] >= 1) L2 = exB[(size_t) (ri & 4095)] * (1 - fr) + exB[(size_t) ((ri + 1) & 4095)] * fr; else R2 = exB[(size_t) (4096 + (ri & 4095))] * (1 - fr) + exB[(size_t) (4096 + ((ri + 1) & 4095))] * fr; } exW = (w + 1) & 4095;
      const double mid = (L2 + R2) * 0.5, sd = (L2 - R2) * 0.5; exLp += exA * (sd - exLp); const double sh = (sd - exLp) * S[I::exw], mx = S[I::exmix]; l += (mid + sh - l) * mx; r += (mid - sh - r) * mx; }
    break; }
    case 8: {
    if (m & FXB::CHO) { const int c_ = cw; chL[(size_t) c_] = (float) l; chR[(size_t) c_] = (float) r; cp += f.cinc; if (cp >= 1) cp -= 1; const double cpp = cp; const auto& SIN = e.SIN;
      const double da = 0.011 * sr + f.chD * SIN[(size_t) (toI32 (cpp * SINN) & SINM)], db = 0.013 * sr + f.chD * SIN[(size_t) (toI32 (frac (cpp + 0.27) * SINN) & SINM)], ra = c_ - da + 4096, rb = c_ - db + 4096; const int ia = toI32 (ra), ib = toI32 (rb);
      const double ca = chL[(size_t) (ia & 4095)] + ((double) chL[(size_t) ((ia + 1) & 4095)] - chL[(size_t) (ia & 4095)]) * (ra - ia), cb = chR[(size_t) (ib & 4095)] + ((double) chR[(size_t) ((ib + 1) & 4095)] - chR[(size_t) (ib & 4095)]) * (rb - ib); l += (cb - l * 0.3) * f.chM * 0.7; r += (ca - r * 0.3) * f.chM * 0.7; cw = (c_ + 1) & 4095; }
    break; }
    case 9: {
    if (m & FXB::VOW) { const double* C = f.vwC; double* Z = vwZ; const double kn = 1.1 / std::sqrt (S[I::vowq]); double yl = 0, yr = 0;
      for (int b = 0; b < 3; b++) for (int c = 0; c < 2; c++) { const int o = c * 9 + b * 3, z = c * 6 + b * 2; const double x = c ? r : l, v3 = x - Z[z + 1], v1 = C[o] * Z[z] + C[o + 1] * v3, v2 = Z[z + 1] + C[o + 1] * Z[z] + C[o + 2] * v3; Z[z] = 2 * v1 - Z[z]; Z[z + 1] = 2 * v2 - Z[z + 1]; if (c) yr += v1 * VOWG[b]; else yl += v1 * VOWG[b]; }
      l += (yl * kn - l) * f.vwM; r += (yr * kn - r) * f.vwM; }
    break; }
    case 10: {
    if (m & FXB::BW) { const double mm = (l + r) * 0.5, sd = (l - r) * 0.5; w1[0] += f.wAL * (mm - w1[0]); w1[1] += f.wAL * (sd - w1[1]); w2[0] += f.wAH * (mm - w2[0]); w2[1] += f.wAH * (sd - w2[1]);
      const double mL = w1[0], sL = w1[1], mH = mm - w2[0], sH = sd - w2[1], mM = mm - mL - mH, sM = sd - sL - sH; l = mL + sL * f.wLo + mM + sM * f.wMid + mH + sH * f.wHi; const double rm = mM - sM * f.wMid; r = mL - sL * f.wLo + rm * (1 - 2 * f.wPh) + mH - sH * f.wHi; }
    break; }
    case 11: {
    if (m & FXB::BLR) { for (int c = 0; c < 2; c++) { auto& buf = blB[c]; const double x0 = c ? r : l; const int bi = blI[c]; const double yd = buf[(size_t) ((bi - (c ? 4211 : 4093)) & 8191)]; blLp[c] = (float) (blLp[c] + f.blDamp * (yd - blLp[c])); double y = x0 * f.blIn + f.blFb * blLp[c];
        for (int k = 0; k < 4; k++) { auto& a = blA[c * 4 + k]; const int ai = blAI[c * 4 + k]; const double d = a[(size_t) ai], yy = d - 0.62 * y; a[(size_t) ai] = (float) (y + 0.62 * yy); blAI[c * 4 + k] = ai + 1 >= (int) a.size() ? 0 : ai + 1; y = yy; }
        buf[(size_t) bi] = (float) y; blI[c] = (bi + 1) & 8191; const double o = x0 * (1 - f.blurM) + y * f.blurM * 1.1; if (c) r = o; else l = o; } }
    break; }
    case 12: {
    if (m & FXB::TEQ) { const double* C = e8c; double* Z = e8s; for (int b = 0; b < 8; b++) { const int nS = e8k[b]; if (! nS) continue; const int o = b * 5; const double c0 = C[o], c1 = C[o + 1], c2 = C[o + 2], c3 = C[o + 3], c4 = C[o + 4];
        for (int st = 0; st < nS; st++) { int z = (b * 2 + st) * 8; double y = c0 * l + c1 * Z[z] + c2 * Z[z + 1] - c3 * Z[z + 2] - c4 * Z[z + 3]; Z[z + 1] = Z[z]; Z[z] = l; Z[z + 3] = Z[z + 2]; Z[z + 2] = y; l = y; z += 4; y = c0 * r + c1 * Z[z] + c2 * Z[z + 1] - c3 * Z[z + 2] - c4 * Z[z + 3]; Z[z + 1] = Z[z]; Z[z] = r; Z[z + 3] = Z[z + 2]; Z[z + 2] = y; r = y; } }
      if (! (l > -9 && l < 9)) { for (auto& q : e8s) q = 0; l = 0; r = 0; } }
    break; }
    case 13: {
    if (m & FXB::TF) { tf.run (l, r); l = tf.oL; r = tf.oR; } if (m & FXB::RLP) { rf.run (l, r); l = rf.oL; r = rf.oR; }
    break; }
    case 14: {
    if (m & FXB::LC) { lcL += f.lcA * (l - lcL); lcR += f.lcA * (r - lcR); l -= lcL; r -= lcR; }
    break; }
    case 15: {
    if (m & FXB::HIS) { const double hs = f.hiss * (e.drx && e.hsdA ? e.hsdA[hsi < e.hsN - 1 ? hsi++ : e.hsN - 1] : 1); hn += 0.3 * ((nz.next() * 2 - 1) - hn); l += hn * hs; r += hn * hs * 0.9; }
    break; }
    case 16: {
    if (m & FXB::LOF) { hold += f.srr; if (hold >= 1) { hold -= 1; hL = jround (l * f.qz) / f.qz; hR = jround (r * f.qz) / f.qz; } l = l + (hL - l) * f.lfmix; r = r + (hR - r) * f.lfmix; }
    break; }
    case 17: {
    if (m & FXB::GAT) { gph += f.gInc; if (gph >= 1) gph -= std::floor (gph); const double tg = gph < f.gwid ? 1 : 0; gg += (tg - gg) * f.gK; l *= gg; r *= gg; }
    break; }
    case 18: {
    if ((m & FXB::OTT) && f.qE[0] > 0.001) { if ((toI32 (t) & 31) == 0) ott.setF (f.ottLo, f.ottHi); ott.process (l, r, f.qE); l = ott.oL; r = ott.oR; }
    break; }
    default: break; }
    t++; oL = l; oR = r; }
};
inline double ekTan (double f, double sr) { return std::tan (PI * std::min (std::max (f, 10.0), sr * 0.45) / sr); }
template <class Z> inline double ekSv (Z& z, int o, double x, double g, double k, int md) { const double a1 = 1 / (1 + g * (g + k)), v3 = x - z[o + 1], v1 = a1 * (z[o] + g * v3), v2 = z[o + 1] + g * v1; z[o] = 2 * v1 - z[o]; z[o + 1] = 2 * v2 - z[o + 1]; return md == 0 ? v2 : md == 1 ? x - k * v1 - v2 : v1 * k; }
template <class C> inline void ekBq (C& c, int o, int ty, double f, double g, double q, double sr) { const double A = std::pow (10.0, g / 40), w = 2 * PI * std::min (f, sr * 0.45) / sr, cs = std::cos (w), sn = std::sin (w), al = sn / (2 * std::max (0.05, q)); double b0, b1, b2, a0, a1, a2;
  if (ty == 0) { b0 = 1 + al * A; b1 = -2 * cs; b2 = 1 - al * A; a0 = 1 + al / A; a1 = -2 * cs; a2 = 1 - al / A; }
  else { const double sq = 2 * std::sqrt (A) * al, s1 = ty == 1 ? 1 : -1; b0 = A * ((A + 1) - s1 * (A - 1) * cs + sq); b1 = s1 * 2 * A * ((A - 1) - s1 * (A + 1) * cs); b2 = A * ((A + 1) - s1 * (A - 1) * cs - sq); a0 = (A + 1) + s1 * (A - 1) * cs + sq; a1 = -s1 * 2 * ((A - 1) + s1 * (A + 1) * cs); a2 = (A + 1) + s1 * (A - 1) * cs - sq; }
  c[o] = b0 / a0; c[o + 1] = b1 / a0; c[o + 2] = b2 / a0; c[o + 3] = a1 / a0; c[o + 4] = a2 / a0; }
template <class C, class Z> inline double ekBqR (const C& c, int o, Z& z, int zo, double x) { const double y = c[o] * x + z[zo]; z[zo] = c[o + 1] * x - c[o + 3] * y + z[zo + 1]; z[zo + 1] = c[o + 2] * x - c[o + 4] * y; return y; }
} // namespace mg
