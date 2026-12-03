// Pitch delay, Stretch verb, Crystal vocoder, Arrange — traducción directa de la web.
#pragma once
#include "Chops.h"
namespace mg {
static const int PSHN = 1 << 16, PSHM = PSHN - 1; static const int PSAPL[4] = { 142, 107, 379, 277 };
struct PShift { std::vector<float> b[2], ap[2]; int w = 0, aw = 0; double ph = 0, pp[2] {}, j[2] {}; GRng R { 777 }; double oL = 0, oR = 0, W = 2400, inc = 0, sm = 0, pit = 0; int apd[4] {}; double apg = 0;
  PShift() { b[0].assign (PSHN, 0.f); b[1].assign (PSHN, 0.f); ap[0].assign (4096, 0.f); ap[1].assign (4096, 0.f); }
  void setup (double semi, double s, double sr, double gs = 1) { pit = semi; W = std::max (48.0, (double) jround (sr * (0.045 + 0.2 * s) * gs)); inc = (1 - std::pow (2.0, semi / 12)) / W; sm = s; apg = 0.62 * s; for (int k = 0; k < 4; k++) apd[k] = (int) clamp (jround (PSAPL[k] * (1 + 2 * s) * gs * sr / 48000), 1, 1000); }
  void run (double xL, double xR) { if (apg > 0) { const double g = apg; for (int c = 0; c < 2; c++) { double x = c ? xR : xL; auto& A = ap[c]; for (int k = 0; k < 4; k++) { const int o = k * 1024; const double y = A[(size_t) (o + ((aw - apd[k]) & 1023))], out = y - g * x; A[(size_t) (o + aw)] = (float) (x + g * out); x = out; } if (c) xR = x; else xL = x; } aw = (aw + 1) & 1023; }
    if (pit == 0) { oL = xL; oR = xR; return; }
    const int ww = w; b[0][(size_t) ww] = (float) xL; b[1][(size_t) ww] = (float) xR; double p_ = ph + inc; p_ -= std::floor (p_); ph = p_; double L = 0, R_ = 0;
    for (int t = 0; t < 2; t++) { double p = p_ + t * 0.5; p -= std::floor (p); if (std::abs (p - pp[t]) > 0.5) j[t] = R.next() * sm * W * 0.5; pp[t] = p;
      const double d = p * W + 2 + j[t], rp = ww - d + PSHN, r0 = std::floor (rp), f = rp - r0, s = std::sin (PI * p), gn = s * s; const auto& A = b[0]; const auto& B = b[1]; const int i0 = toI32 (r0) & PSHM, i1 = toI32 (r0 + 1) & PSHM;
      L += (A[(size_t) i0] + ((double) A[(size_t) i1] - A[(size_t) i0]) * f) * gn; R_ += (B[(size_t) i0] + ((double) B[(size_t) i1] - B[(size_t) i0]) * f) * gn; }
    w = (ww + 1) & PSHM; oL = L; oR = R_; } };
static const int VSN = 1 << 18, VSM = VSN - 1, VSG = 8;
struct VsGrain { int act = 0; double pos = 0, inc = 1, age = 0, len = 1, gL = 1, gR = 1; };
struct VStr { double sr; std::vector<float> bL, bR; double wA = 0, rh = 0, cnt = 0; GRng R { 9091 }; double oL = 0, oR = 0, lpL = 0, lpR = 0, fL = 0, fR = 0; int act = 0; VsGrain g[VSG]; double amt = 4, G = 8000, ratio = 1, jit = 0; int frz = 0; double tc = 1, wd = 0, pg[2] {};
  explicit VStr (double s) : sr (s) { bL.assign (VSN, 0.f); bR.assign (VSN, 0.f); }
  template <class PA, class SA> void block (const PA& P, const SA& S) { amt = S[I::vs_amt]; G = std::max (64.0, jround (S[I::vs_grain] / 1000 * sr)); ratio = std::pow (2.0, toI32 (P[I::vs_pit]) / 12.0); jit = S[I::vs_jit]; frz = P[I::vs_frz] >= 1 ? 1 : 0; tc = 1 - std::exp (-TAU * std::min (S[I::vs_tone], sr * 0.45) / sr); wd = S[I::vs_width]; }
  void step (double xL, double xR) { const double guard = G * ratio + 64, lagMax = std::min ((double) VSN - G * 4 - 64, 3 * sr);
    if (! frz) { const int w = toI32 (wA) & VSM; bL[(size_t) w] = (float) xL; bR[(size_t) w] = (float) xR; wA++; }
    rh += 1 / amt; const double lag = wA - rh;
    if (frz) { if (lag < guard) rh -= std::max (G, std::min (lagMax, 4 * sr) - guard); }
    else { if (lag < guard) rh = wA - guard; else if (lag > lagMax) rh = wA - guard - R.next() * G; }
    if (--cnt <= 0) { cnt += std::max (16.0, jround (G / 4)); VsGrain* gg = nullptr; for (auto& q : g) if (! q.act) { gg = &q; break; }
      if (gg) { gg->act = 1; gg->pos = rh - R.next() * jit * G * 2; gg->inc = ratio * (1 + (R.next() - 0.5) * jit * 0.006); gg->age = 0; gg->len = G; ggPan ((R.next() - 0.5) * 2 * wd, pg, 0); gg->gL = pg[0] * 1.41421356; gg->gR = pg[1] * 1.41421356; } }
    double L = 0, R_ = 0; for (int i = 0; i < VSG; i++) { auto& q = g[i]; if (! q.act) continue; const double p0 = std::floor (q.pos), f = q.pos - p0; const int i0 = toI32 (p0) & VSM, i1 = toI32 (p0 + 1) & VSM; const double h = 0.5 - 0.5 * std::cos (TAU * q.age / q.len);
      L += (bL[(size_t) i0] + ((double) bL[(size_t) i1] - bL[(size_t) i0]) * f) * h * q.gL; R_ += (bR[(size_t) i0] + ((double) bR[(size_t) i1] - bR[(size_t) i0]) * f) * h * q.gR; q.pos += q.inc; if (++q.age >= q.len) q.act = 0; }
    lpL += tc * (L * 0.5 - lpL); lpR += tc * (R_ * 0.5 - lpR); oL = lpL; oR = lpR; } };
static const int VXP = 96, VXT = 1 + VXP;
struct Vox { double sr; int np = 0; double ft[VXP] {}, fc[VXP] {}, c[VXP] {}, s[VXP] {}, rc[VXP] {}, rs[VXP] {}, b0[VXP] {}, a1[VXP] {}, a2[VXP] {}, x1[VXP] {}, x2[VXP] {}, y1[VXP] {}, y2[VXP] {}, env[VXP] {}, gw[VXP] {}, pL[VXP] {}, pR[VXP] {}, hh[VXP] {};
  double ka = 0.01, kr = 0.001, uLP = 0, uEnv = 0; uint32_t nx = 12345; double nLP = 0, uk = 0.4, nk = 0.5, unv = 0, oL = 0, oR = 0, nt[NV * 2] {}, pg[2] {};
  explicit Vox (double s) : sr (s) {}
  template <class E> void block (E& e, int N) { const auto& P = e.P; const auto& S = e.S; int nn = 0; const int car = toI32 (P[I::vx_car]);
    for (int q = 0; q < e.chordN; q++) { const double x = e.chord[q]; int j = nn - 1; while (j >= 0 && nt[j] > x) { nt[j + 1] = nt[j]; j--; } nt[j + 1] = x; nn++; }
    if (nn > 0 && car == 1) { const int m = nn; for (int q = 0; q < m && nn < NV * 2; q++) nt[nn++] = nt[q] + 12; } else if (nn > 0 && car == 2) nn = 1; else if (nn > 0 && car == 3) { nt[1] = nt[0] + 7; nt[2] = nt[0] + 12; nn = 3; }
    const int H = (int) clamp (toI32 (P[I::vx_harm]), 1, 24); const double fmax = std::min (16000.0, sr * 0.45); int n2 = 0;
    for (int q = 0; q < nn && n2 < VXP; q++) { const double f0 = mtof (nt[q]); for (int h = 1; h <= H && n2 < VXP; h++) { const double f = f0 * h; if (f > fmax) break; if (n2 >= np) { fc[n2] = f; c[n2] = 1; s[n2] = 0; env[n2] = 0; x1[n2] = 0; x2[n2] = 0; y1[n2] = 0; y2[n2] = 0; } ft[n2] = f; hh[n2] = h; n2++; } }
    np = n2; const double gl = S[I::vx_glide], gk = gl > 0 ? 1 - std::exp (-N / (gl / 1000 * sr)) : 1, Q = S[I::vx_q], sh = S[I::vx_shift], tilt = S[I::vx_tilt], det = S[I::vx_det], sp = S[I::vx_spread], nrm = 6 / std::sqrt ((double) std::max (1, np));
    for (int i = 0; i < np; i++) { fc[i] += (ft[i] - fc[i]) * gk; const double fd = fc[i] * std::pow (2.0, (gg01 (i * 17 + 5) - 0.5) * 2 * det / 1200), w = TAU * fd / sr; rc[i] = std::cos (w); rs[i] = std::sin (w);
      const double wa = TAU * std::min (sr * 0.45, fc[i] * sh) / sr, cs = std::cos (wa), al = std::sin (wa) / (2 * Q), a0 = 1 + al; b0[i] = al / a0; a1[i] = -2 * cs / a0; a2[i] = (1 - al) / a0;
      gw[i] = std::pow (hh[i], -0.5 + tilt) * nrm; ggPan ((i % 2 ? 1 : -1) * sp * (0.3 + 0.7 * std::min (1.0, hh[i] / 6)), pg, 0); pL[i] = pg[0]; pR[i] = pg[1];
      const double m = 1.5 - 0.5 * (c[i] * c[i] + s[i] * s[i]); c[i] *= m; s[i] *= m; }
    ka = 1 - std::exp (-1 / (S[I::vx_att] / 1000 * sr)); kr = 1 - std::exp (-1 / (S[I::vx_rel] / 1000 * sr)); uk = 1 - std::exp (-TAU * 4000 / sr); nk = 1 - std::exp (-TAU * 6000 / sr); unv = S[I::vx_unv]; }
  void step (double m) { double L = 0, R = 0;
    for (int i = 0; i < np; i++) { const double y = b0[i] * (m - x2[i]) - a1[i] * y1[i] - a2[i] * y2[i]; x2[i] = x1[i]; x1[i] = m; y2[i] = y1[i]; y1[i] = y;
      const double a = std::abs (y); env[i] += (a > env[i] ? ka : kr) * (a - env[i]);
      const double cc = c[i], ss = s[i], nc = cc * rc[i] - ss * rs[i], ns = ss * rc[i] + cc * rs[i]; c[i] = nc; s[i] = ns; const double v = ns * env[i] * gw[i]; L += v * pL[i]; R += v * pR[i]; }
    if (unv > 0) { const double hp = m - uLP; uLP += uk * (m - uLP); const double a = std::abs (hp); uEnv += (a > uEnv ? ka : kr) * (a - uEnv);
      uint32_t x = nx; x ^= x << 13; x ^= x >> 17; x ^= x << 5; nx = x; const double nz = nx / 4294967296.0 * 2 - 1, nh = nz - nLP; nLP += nk * (nz - nLP); const double u = nh * uEnv * unv * 3; L += u; R -= u * 0.3; R += u * 1.3; }
    oL = L; oR = R; }
  int tele (float* o, int k) { o[k++] = (float) np; for (int i = 0; i < VXP; i++) o[k++] = (float) (i < np ? env[i] * gw[i] : 0); return k; } };
static const int ARRF[4][8] = { { 0, 4, 5, 7, 31, 17, 6, 31 }, { 1, 5, 4, 12, 8, 10, 3, 29 }, { 4, 8, 6, 10, 5, 9, 12, 31 }, { 0, 1, 1, 5, 5, 13, 13, 31 } };
inline int arrMask (int form, long long sec, int sd) { if (form < 4) return ARRF[form][(((sec + sd) % 8) + 8) % 8];
  int m = 0; for (int b = 0; b < 5; b++) { const int per = 1 + (b * 7 + sd) % 3; const double q = std::floor ((double) sec / per); if (gg01 (sd * 977.0 + q * 131 + b * 7717) < 0.55) m |= 1 << b; } if (! (m & 14)) m |= 4; return m; }
namespace FXB { enum : int { EQ = 1, DSP = 2, PH = 4, FL = 8, WID = 16, DRV = 32, CHO = 64, VOW = 128, BW = 256, BLR = 512, LC = 1024, HIS = 2048, LOF = 4096, GAT = 8192, OTT = 16384, TEQ = 32768, EXP = 65536, TF = 131072, RLP = 262144, DMO = 524288, HYP = 1048576 }; }
struct RtpDef { const char* id; int bits; };
// módulos que el usuario mueve enteros: unidades de la cadena del rack (ver FxRack::run)
static const int FXMOD_N[8] = { 1, 2, 5, 1, 4, 3, 2, 1 }; static const int FXMOD[8][5] = { { 6 }, { 5, 16 }, { 0, 12, 13, 14, 9 }, { 1 }, { 2, 3, 8, 17 }, { 4, 10, 7 }, { 11, 15 }, { 18 } };
static const RtpDef RTP[17] = { { "rt_eq", FXB::EQ }, { "rt_dsp", FXB::DSP }, { "rt_ph", FXB::PH }, { "rt_fl", FXB::FL }, { "rt_wid", FXB::WID | FXB::BW }, { "rt_drv", FXB::DRV }, { "rt_cho", FXB::CHO }, { "rt_vow", FXB::VOW }, { "rt_blr", FXB::BLR }, { "rt_lcut", FXB::LC }, { "rt_his", FXB::HIS }, { "rt_lofi", FXB::LOF }, { "rt_gat", FXB::GAT }, { "rt_ott", FXB::OTT }, { "rt_hyp", FXB::HYP }, { "rt_exp", FXB::EXP }, { "rt_dmo", FXB::DMO } };
} // namespace mg
