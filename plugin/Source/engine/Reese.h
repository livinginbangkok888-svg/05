// Motor Reese del SUB (modo Reese): port 1:1 de RZFactory (la web). 3 osciladores de wavetable con unison y warps, sub, noise,
// 2 filtros, drive de voz, 3 envolventes, 4 LFOs, matriz de modulación, macros y FX reducidos (Hyper, Distortion, Tape, Compressor, OTT, EQ, Filter).
// Monofónico (una voz, modo Mono o Legato). Mismo orden de operaciones y mismos tipos (float donde la web usa Float32Array).
#pragma once
#include <cmath>
#include <vector>
#include <array>
#include <memory>
#include <mutex>
#include <atomic>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include "RzParams.h"

namespace rz {

static constexpr double TAU = 6.283185307179586, PI_ = 3.141592653589793;
static constexpr int BS = 16, N = 2048, N1 = N + 1, NF = 16, NMIP = 11, MAXU = 16, NWT = 25, NLFO = 22, LFO_DRAW = 21, NSRC = 17;
inline double clampd (double x, double a, double b) { return x < a ? a : x > b ? b : x; }
inline double jround (double x) { return std::floor (x + 0.5); }
inline double sgn (double x) { return x > 0 ? 1.0 : x < 0 ? -1.0 : 0.0; }
inline double frac1 (double x) { return x - std::floor (x); }
inline double saw (double t) { t = t - std::floor (t); return 1 - 2 * t; }
inline double tanhR (double x) { if (x > 4) return 1; if (x < -4) return -1; const double x2 = x * x; return x * (27 + x2) / (27 + 9 * x2); }
inline int toI (double x) { return (int) x; }

/* ---------- parámetros ---------- */
inline double toN (int i, double v) { const PDef& p = PT[i]; if (p.kind == 'e') return std::log (v / p.min) / std::log (p.max / p.min); return (v - p.min) / (p.max - p.min); }
inline double fromN (int i, double n) { const PDef& p = PT[i]; n = n < 0 ? 0 : n > 1 ? 1 : n; if (p.kind == 'e') return p.min * std::pow (p.max / p.min, n); double v = p.min + (p.max - p.min) * n; if (p.kind != 'l') v = jround (v); return v; }

/* ---------- FFT y wavetables ---------- */
inline void fft (double* re, double* im, int n, bool inv) {
  for (int i = 1, j = 0; i < n; i++) { int b = n >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b; if (i < j) { std::swap (re[i], re[j]); std::swap (im[i], im[j]); } }
  for (int len = 2; len <= n; len <<= 1) { const double a = (inv ? 2 : -2) * PI_ / len, wr = std::cos (a), wi = std::sin (a);
    for (int i = 0; i < n; i += len) { double cr = 1, ci = 0; for (int j = 0; j < len / 2; j++) { const double ur = re[i + j], ui = im[i + j]; const int k = i + j + len / 2; const double vr = re[k] * cr - im[k] * ci, vi = re[k] * ci + im[k] * cr;
        re[i + j] = ur + vr; im[i + j] = ui + vi; re[k] = ur - vr; im[k] = ui - vi; const double t = cr * wr - ci * wi; ci = cr * wi + ci * wr; cr = t; } } }
  if (inv) for (int i = 0; i < n; i++) { re[i] /= n; im[i] /= n; } }
static const double RMA[64] = { 1.33, 0.81283, 0.64565, 0.54954, 0.47315, 0.29854, 0.13183, 0.08511, 0.07943, 0.06761, 0.02818, 0.08913, 0.05888, 0.0507, 0.04519, 0.07943, 0.0335, 0.0389, 0.02661, 0.04416, 0.04571, 0.0439, 0.04217, 0.0405, 0.0389, 0.03737, 0.03589, 0.03447, 0.03311, 0.03181, 0.03055, 0.02934, 0.02818, 0.02707, 0.026, 0.02497, 0.02399, 0.02304, 0.02213, 0.02126, 0.02042, 0.01961, 0.01884, 0.01809, 0.01738, 0.01669, 0.01603, 0.0154, 0.01419, 0.01309, 0.01209, 0.01117, 0.01033, 0.00955, 0.00885, 0.0082, 0.0076, 0.00705, 0.00654, 0.00608, 0.00565, 0.00525, 0.00488, 0.00455 };
struct RMT { double a[2][64], p[2][64]; RMT() { long long s = 9137; auto r = [&s] { s = (s * 16807) % 2147483647; return (double) s / 2147483647.0; };
    for (int v = 0; v < 2; v++) for (int k = 0; k < 64; k++) { a[v][k] = v ? RMA[k] * (0.7 + 0.6 * r()) : RMA[k]; p[v][k] = r() * TAU; } } };
inline const RMT& rmt() { static const RMT t; return t; }
static const double VOW[5][6] = { { 730, 1090, 2440, 1, .5, .25 }, { 530, 1840, 2480, 1, .45, .3 }, { 270, 2290, 3010, 1, .3, .25 }, { 570, 840, 2410, 1, .6, .2 }, { 300, 870, 2240, 1, .35, .15 } };
inline double vowelAmp (int n, double x, double f0, double bw) { const double p = x * 4; const int i = (int) std::min (3.0, std::floor (p)); const double f = p - i; const double* a = VOW[i]; const double* b = VOW[i + 1]; double s = 0;
  for (int k = 0; k < 3; k++) { const double F = a[k] + (b[k] - a[k]) * f, g = a[k + 3] + (b[k + 3] - a[k + 3]) * f, B = bw * (1 + k * .6), h = f0 * n; s += g / (1 + ((h - F) / B) * ((h - F) / B)); } return s; }
// definiciones espectrales (amplitud del armónico n) o temporales (valor en la fase t)
inline bool wtIsSpec (int idx) { static const bool S[NWT] = { 1, 0, 1, 0, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0 }; return S[idx]; }
inline double wtSpec (int idx, int n, double x) {
  switch (idx) {
    case 0: return 1.0 / n;
    case 2: { const double p = x * 3; const int i = (int) std::min (2.0, std::floor (p)); const double f = p - i; const double sh[4] = { n == 1 ? 1.0 : 0.0, (n % 2 ? 1.0 / ((double) n * n) * (std::fmod ((n - 1) / 2.0, 2.0) != 0 ? -1 : 1) : 0.0), 1.0 / n, (n % 2 ? 1.0 / n : 0.0) }; return sh[i] + (sh[i + 1] - sh[i]) * f; }
    case 4: return std::pow ((double) n, -(1 + x * 1.6));
    case 5: return (n % 2 ? 1 : x) / n;
    case 10: return vowelAmp (n, x, 65.4, 90) * (1 / std::sqrt ((double) n)) + .02 / n;
    case 11: return std::abs (std::cos (PI_ * n * (.015 + x * .3))) / n;
    case 12: { const double xx = (x * 1.0); const int order[5] = { 3, 0, 1, 4, 2 }; const double p = xx * 4; const int i = (int) std::min (3.0, std::floor (p)); const double f = p - i; const double A = vowelAmp (n, order[i] / 4.0, 73.4, 60), B = vowelAmp (n, order[i + 1] / 4.0, 73.4, 60); return (A + (B - A) * f) / std::pow ((double) n, .3) + .01 / n; }
    case 14: { const int dr[9] = { 1, 2, 3, 4, 6, 8, 10, 12, 16 }; const double g[9] = { 1, .8, .6, .5, .4, .3, .25, .2, .15 }; int idx2 = -1; for (int k = 0; k < 9; k++) if (dr[k] == n) { idx2 = k; break; } if (idx2 < 0) return 0; const double lim = 1 + x * 8; return idx2 < lim ? g[idx2] * (idx2 + 1 > lim ? lim - idx2 : 1) : 0; }
    case 15: { const double h = 2 + x * 46, q = (n - h) / (1 + h * .08); return .6 / n + 1.2 * std::exp (-q * q) / std::sqrt (1 + h * .15); }
    case 20: { double b = 0; switch (n) { case 1: b = 1; break; case 2: b = .3; break; case 3: b = .1; break; case 4: b = .22; break; case 6: b = .16; break; case 8: b = .13; break; case 11: b = .09; break; case 14: b = .07; break; case 19: b = .05; break; default: b = 0; } return n < 4 ? b : b * (.25 + .75 * x); }
    case 21: return std::pow ((double) n, -(2.3 - 1.1 * x)) * (n % 2 ? 1 : .75);
    case 22: { const double c = 40 + x * 142; return 1.0 / n * std::exp (-(n / c) * (n / c)); }
  } return 0; }
inline double wtTime (int idx, double t, double x) {
  switch (idx) {
    case 1: return saw (t) - x * saw (t + .5);
    case 3: { const double w = .5 - x * .47; t = t - std::floor (t); return t < w ? 1 : -1; }
    case 6: { t = t - std::floor (t); return saw (t * (1 + x * 7)); }
    case 7: { t = t - std::floor (t); const double r = 1 + x * 7, u = std::fmod (t * r, 1.0); return u < .5 ? 1 : -1; }
    case 8: { t = t - std::floor (t); const double dd = .5 - x * .47; const double tp = t < dd ? t * .5 / dd : .5 + (t - dd) * .5 / (1 - dd); return -std::cos (TAU * tp); }
    case 9: return std::sin ((1 + x * 7) * PI_ * .5 * std::sin (TAU * t));
    case 13: { const double k = 1 + x * 7, k0 = std::floor (k), f = k - k0; return saw (t) * (std::cos (TAU * t * k0) * (1 - f) + std::cos (TAU * t * (k0 + 1)) * f); }
    case 16: { const double k = 1 + x * 14; return std::tanh (k * std::sin (TAU * t)) / std::tanh (k); }
    case 17: return std::sin (TAU * t + x * 4 * std::sin (TAU * 2 * t));
    case 18: return std::sin (TAU * t + x * 5 * std::sin (TAU * t));
    case 19: { t = t - std::floor (t); const double tp = std::pow (t, 1 + x * 3); return saw (tp) * .7 + saw (tp * 2 + x * .25) * .3 * x; }
    case 23: { const RMT& R = rmt(); double s = 0; const double w = TAU * t; for (int k = 0; k < 64; k++) { const double a = R.a[0][k] + (R.a[1][k] - R.a[0][k]) * x, p = R.p[0][k] + (R.p[1][k] - R.p[0][k]) * x; s += a * std::sin (w * (k + 1) + p); } return s; }
    case 24: { const double g = 1 + x * 7; return tanhR (g * saw (t)) / tanhR (g); }
  } return 0; }
struct WT { std::vector<float> mips[NMIP]; };
// caché compartida (como la de la web): cada tabla se construye una vez; la UI/el hilo de mensajes la precalienta para no hacerlo en el audio
struct WTCache { std::mutex mu; std::array<std::shared_ptr<WT>, NWT> t {}; std::array<std::atomic<WT*>, NWT> ready {}; WTCache() { for (auto& r : ready) r.store (nullptr); } };
inline WTCache& wtc() { static WTCache c; return c; }
inline std::shared_ptr<WT> makeWT (int idx) { auto w = std::make_shared<WT>(); for (int m = 0; m < NMIP; m++) w->mips[m].assign ((size_t) (NF * N1 + 2), 0.f);
  std::vector<double> re (N), im (N), r2 (N), i2 (N); const bool sp = wtIsSpec (idx);
  for (int f = 0; f < NF; f++) { const double x = (double) f / (NF - 1); std::fill (re.begin(), re.end(), 0.0); std::fill (im.begin(), im.end(), 0.0);
    if (sp) { for (int n = 1; n < N / 2; n++) { const double a = wtSpec (idx, n, x); if (! (a != 0) || a != a) continue; im[(size_t) n] = -a * N / 2; im[(size_t) (N - n)] = a * N / 2; } }
    else { for (int i = 0; i < N; i++) re[(size_t) i] = wtTime (idx, (double) i / N, x); fft (re.data(), im.data(), N, false); }
    re[0] = im[0] = 0; re[N / 2] = im[N / 2] = 0; double scale = 1;
    for (int m = 0; m < NMIP; m++) { const int lim = (N / 2) >> m; std::fill (r2.begin(), r2.end(), 0.0); std::fill (i2.begin(), i2.end(), 0.0);
      for (int n = 1; n < std::max (2, lim); n++) { r2[(size_t) n] = re[(size_t) n]; i2[(size_t) n] = im[(size_t) n]; r2[(size_t) (N - n)] = re[(size_t) (N - n)]; i2[(size_t) (N - n)] = im[(size_t) (N - n)]; }
      fft (r2.data(), i2.data(), N, true);
      if (m == 0) { double pk = 0; for (int i = 0; i < N; i++) pk = std::max (pk, std::abs (r2[(size_t) i])); scale = pk > 1e-9 ? 1 / pk : 1; }
      float* T = w->mips[m].data(); const int o = f * N1; for (int i = 0; i < N; i++) T[o + i] = (float) (r2[(size_t) i] * scale); T[o + N] = T[o]; } }
  return w; }
inline int wtIdx (double v) { const int k = (int) v; return (k == v && k >= 0 && k < NWT) ? k : 0; }
inline const WT* buildWT (int idx) { WTCache& c = wtc(); if (WT* p = c.ready[(size_t) idx].load (std::memory_order_acquire)) return p;
  std::lock_guard<std::mutex> lk (c.mu); if (! c.t[(size_t) idx]) { c.t[(size_t) idx] = makeWT (idx); c.ready[(size_t) idx].store (c.t[(size_t) idx].get(), std::memory_order_release); } return c.t[(size_t) idx].get(); }
inline void prewarm (double idx) { buildWT (wtIdx (idx)); }

/* ---------- formas de LFO ---------- */
using Tab = std::array<float, 256>;
inline Tab stepsShape (const std::vector<double>& arr, double sm) { Tab o {}; const int L = (int) arr.size(); if (L <= 0) return o;
  for (int i = 0; i < 256; i++) { const double p = (double) i / 256 * L; const int k = (int) std::floor (p); const double f = p - k, a = arr[(size_t) k], b = arr[(size_t) ((k + 1) % L)]; double t = sm <= 0 ? 0 : f < 1 - sm ? 0 : (f - (1 - sm)) / sm; t = .5 - .5 * std::cos (PI_ * t); o[(size_t) i] = (float) (a + (b - a) * t); } return o; }
template <class F> Tab fnShape (F fn) { Tab o {}; for (int i = 0; i < 256; i++) o[(size_t) i] = (float) clampd (fn ((double) i / 256), 0, 1); return o; }
template <class F> double wrapS (F f, double e, double x) { const double v = f (x); if (x > 1 - e) { const double t = (x - (1 - e)) / e; return v + (f (0.0) - v) * (.5 - .5 * std::cos (PI_ * t)); } return v; }
struct LfoTabs { Tab t[NLFO - 1];
  LfoTabs() { long long seed = 777; auto rnd = [&seed] { seed = (seed * 16807) % 2147483647; return (double) seed / 2147483647.0; };
    std::vector<double> SH16 (16), SR8 (8); for (auto& v : SH16) v = rnd(); seed = 4242; for (auto& v : SR8) v = rnd();
    const double e5 = std::exp (-5.0);
    t[0] = fnShape ([] (double x) { return .5 - .5 * std::cos (TAU * x); });
    t[1] = fnShape ([] (double x) { return x < .5 ? 2 * x : 2 - 2 * x; });
    t[2] = fnShape ([] (double x) { return wrapS ([] (double y) { return 1 - y; }, .02, x); });
    t[3] = fnShape ([] (double x) { return wrapS ([] (double y) { return y; }, .02, x); });
    t[4] = stepsShape ({ 1, 0 }, .04); t[5] = stepsShape ({ 1, 0, 0, 0 }, .05);
    t[6] = fnShape ([e5] (double x) { return wrapS ([e5] (double y) { return (std::exp (-5 * y) - e5) / (1 - e5); }, .02, x); });
    t[7] = fnShape ([e5] (double x) { return wrapS ([e5] (double y) { return (std::exp (-5 * (1 - y)) - e5) / (1 - e5); }, .02, x); });
    t[8] = fnShape ([] (double x) { return std::abs (std::cos (PI_ * 2.5 * x)) * (1 - x * .7); });
    t[9] = stepsShape (SH16, .03); t[10] = stepsShape (SR8, 1);
    t[11] = stepsShape ({ 1, .15, .6, .05, .9, .3, .75, 0 }, .25); t[12] = stepsShape ({ 0, 1, .2, .8, .1, .6, 1, .3 }, .35);
    t[13] = stepsShape ({ 1, 1, .3, 0, .7, .2, 1, .5, .1, .8, .4, 0, 1, .6, .2, .9 }, .3); t[14] = stepsShape ({ .2, .9, .4, 1, .1, .7, .3, .8 }, .9);
    t[15] = stepsShape ({ 1, 0, 1, 0, 1, 1, 0, 0 }, .1); t[16] = stepsShape ({ 1, 1, 0, 1, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 1, 0 }, .08);
    t[17] = fnShape ([] (double x) { return x < .015 ? x / .015 : std::pow (std::max (0.0, 1 - (x - .015) / .5), 2); });
    t[18] = fnShape ([] (double x) { const double u = std::fmod (x * 3, 1.0); return u > .97 ? (u - .97) / .03 : 1 - u / .97; });
    t[19] = stepsShape ({ 0, .33, .66, 1 }, .1);
    t[20] = fnShape ([] (double x) { return .5 - .5 * std::cos (TAU * 2 * x); }); } };
inline const LfoTabs& lfot() { static const LfoTabs t; return t; }
static const double DIVB[19] = { 32, 16, 8, 4, 2, 4.0 / 3, 3, 1, 2.0 / 3, 1.5, .5, 1.0 / 3, .75, .25, 1.0 / 6, .375, .125, 1.0 / 12, .0625 };
static const int WOUT[17] = { 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1, 0 };
inline const std::array<double, 16>& urnd() { static const std::array<double, 16> u = [] { std::array<double, 16> a {}; for (int i = 0; i < 16; i++) { const double x = std::sin (i * 12.9898 + 78.233) * 43758.5453; a[(size_t) i] = (x - std::floor (x)) * 2 - 1; } return a; }(); return u; }

/* ---------- filtros ---------- */
struct Filt { double s[96] {}; float cb[2][8192] {}; int cw = 0; float dry[BS * 2] {}; double pco[6] {}; float ftL[BS] {}, ftR[BS] {}, faL[BS] {}, faR[BS] {};
  void reset() { std::fill (std::begin (s), std::end (s), 0.0); std::fill (&cb[0][0], &cb[0][0] + 2 * 8192, 0.f); }
  void run (int type, float* L, float* R, int n, double fc, double res, double drv, double mor, double mix, double sr) {
    float* dr = dry; if (mix < 1) for (int i = 0; i < n; i++) { dr[i] = L[i]; dr[i + BS] = R[i]; }
    if (drv > .001) { const double g = 1 + drv * 7, c = 1 / (1 + drv * 1.6); for (int i = 0; i < n; i++) { L[i] = (float) (tanhR (L[i] * g) * c); R[i] = (float) (tanhR (R[i] * g) * c); } }
    fc = clampd (fc, 15, sr * .45);
    switch (type) {
      case 0: { const double k = 2 - res * 1.96; svf (L, R, n, fc, k, 0, 0, sr); break; }
      case 1: { const double k2 = std::max (.02, .765 - res * .745); svf (L, R, n, fc, 1.848, 0, 0, sr); svf (L, R, n, fc, k2, 0, 4, sr); break; }
      case 2: ladder (L, R, n, fc, res, sr); break;
      case 3: { const double k = std::max (.04, 1.4 - res * 1.36); svf (L, R, n, fc, k, 6, 0, sr); break; }
      case 4: { const double k = 2 - res * 1.96; svf (L, R, n, fc, k, 2, 0, sr); break; }
      case 5: { const double k2 = std::max (.02, .765 - res * .745); svf (L, R, n, fc, 1.848, 2, 0, sr); svf (L, R, n, fc, k2, 2, 4, sr); break; }
      case 6: { const double k = std::max (.1, 2 - res * 1.9); svf (L, R, n, fc, k, 3, 0, sr); break; }
      case 7: { const double k = 1 / (.7 + res * 10); svf (L, R, n, fc, k, 7, 0, sr); break; }
      case 8: comb (L, R, n, fc, res, mor, 1, sr); break;
      case 9: comb (L, R, n, fc, res, mor, -1, sr); break;
      case 10: formant (L, R, n, fc, res, mor, sr); break;
      case 11: phaser (L, R, n, fc, res, mor, sr); break;
      default: break; }
    if (mix < 1) { const double w = mix, q = 1 - mix; for (int i = 0; i < n; i++) { L[i] = (float) (L[i] * w + dr[i] * q); R[i] = (float) (R[i] * w + dr[i + BS] * q); } } }
  void svf (float* L, float* R, int n, double fc, double k, int mode, int o, double sr) { const double g = std::tan (PI_ * fc / sr), a1 = 1 / (1 + g * (g + k)), a2 = g * a1, a3 = g * a2;
    for (int c = 0; c < 2; c++) { float* B = c ? R : L; const int so = o + c * 2; double ic1 = s[so], ic2 = s[so + 1];
      for (int i = 0; i < n; i++) { const double v0 = B[i], v3 = v0 - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3; ic1 = 2 * v1 - ic1; ic2 = 2 * v2 - ic2; double y;
        switch (mode) { case 0: y = v2; break; case 2: y = v0 - k * v1 - v2; break; case 3: y = v0 - k * v1; break; case 6: y = v1 * k; break; case 7: y = v0 + v1 * k * 3; break; default: y = v2; }
        B[i] = (float) y; } s[so] = ic1; s[so + 1] = ic2; } }
  void ladder (float* L, float* R, int n, double fc, double res, double sr) { const double g = 1 - std::exp (-TAU * fc / sr), k = res * 4.1, comp = 1 + res * 1.2;
    for (int c = 0; c < 2; c++) { float* B = c ? R : L; const int o = 10 + c * 4; double y1 = s[o], y2 = s[o + 1], y3 = s[o + 2], y4 = s[o + 3];
      for (int i = 0; i < n; i++) { const double x = tanhR (B[i] - k * (y4 - B[i] * .15)); y1 += g * (x - y1); y2 += g * (y1 - y2); y3 += g * (y2 - y3); y4 += g * (y3 - y4); B[i] = (float) (y4 * comp); }
      s[o] = y1; s[o + 1] = y2; s[o + 2] = y3; s[o + 3] = y4; } }
  void comb (float* L, float* R, int n, double fc, double res, double mor, double sg, double sr) { const double D = clampd (sr / fc, 2, 8000), fb = sg * res * .97, dc = 1 - mor * .85; const int M = 8191; int w = cw; const double out = 1 - std::abs (fb) * .55;
    for (int i = 0; i < n; i++) { const double rp = w - D; const int ri = (int) std::floor (rp); const double f = rp - ri;
      for (int c = 0; c < 2; c++) { float* buf = cb[c]; float* B = c ? R : L; const double a = buf[ri & M], b = buf[(ri + 1) & M]; const double yd = a + (b - a) * f; const int lo = 20 + c; s[lo] += (yd - s[lo]) * dc; const double y = B[i] + fb * s[lo]; buf[w & M] = (float) (y > 3 ? 3 : y < -3 ? -3 : y); B[i] = (float) (y * out); }
      w++; } cw = w & M; }
  void formant (float* L, float* R, int n, double fc, double res, double mor, double sr) { const double p = mor * 4; const int vi = (int) std::min (3.0, std::floor (p)); const double f = p - vi; const double* a = VOW[vi]; const double* b = VOW[vi + 1]; const double sh = fc / 1000, k = 1 / (4 + res * 16);
    for (int i = 0; i < n; i++) { faL[i] = (float) (L[i] * .06); faR[i] = (float) (R[i] * .06); }
    for (int q = 0; q < 3; q++) { const double F = clampd ((a[q] + (b[q] - a[q]) * f) * sh, 40, sr * .45), G = (a[q + 3] + (b[q + 3] - a[q + 3]) * f) * 2.2;
      for (int i = 0; i < n; i++) { ftL[i] = L[i]; ftR[i] = R[i]; } svf (ftL, ftR, n, F, k, 6, 30 + q * 4, sr);
      for (int i = 0; i < n; i++) { faL[i] = (float) (faL[i] + ftL[i] * G); faR[i] = (float) (faR[i] + ftR[i] * G); } }
    for (int i = 0; i < n; i++) { L[i] = faL[i]; R[i] = faR[i]; } }
  void phaser (float* L, float* R, int n, double fc, double res, double mor, double sr) { const double fb = res * .85;
    for (int j = 0; j < 6; j++) { const double f = clampd (fc * std::pow (2, (j - 2.5) * mor * .6), 20, sr * .45), t = std::tan (PI_ * f / sr); pco[j] = (t - 1) / (t + 1); }
    for (int c = 0; c < 2; c++) { float* B = c ? R : L; const int o = 50 + c * 14; double fbs = s[o + 12];
      for (int i = 0; i < n; i++) { double x = B[i] + fbs * fb; for (int j = 0; j < 6; j++) { const double a = pco[j], x1 = s[o + j * 2], y1 = s[o + j * 2 + 1], y = a * x + x1 - a * y1; s[o + j * 2] = x; s[o + j * 2 + 1] = y; x = y; } fbs = x; B[i] = (float) ((B[i] + x) * .5); }
      s[o + 12] = fbs; } } };

inline double shapeD (int m, double x) { switch (m) {
  case 0: return tanhR (x + .08) - .0798;
  case 1: { x = x > 1.5 ? 1.5 : x < -1.5 ? -1.5 : x; return x - x * x * x / 6.75; }
  case 2: return x > 1 ? 1 : x < -1 ? -1 : x;
  case 3: return x > 0 ? tanhR (x) : tanhR (x * .3) * .55;
  case 4: return x > 0 ? 1 - std::exp (-x) : -(1 - std::exp (x * .6)) * .7;
  case 5: { double u = (x + 1) * .25; u = u - std::floor (u); return 1 - 4 * std::abs (u - .5); }
  case 6: return std::sin (x * 1.5707963);
  case 7: { const double y = x > 1 ? 1 : x < -1 ? -1 : x; return y * std::abs (y); }
  case 8: return x > 1 ? 1 : x < -1 ? -1 : x;
  case 9: return x > 0 ? tanhR (x * 1.4) : tanhR (x * .6) * .8;
  case 10: return tanhR (std::abs (x)) * 1.6 - .5;
  case 11: { const double y = tanhR (x); return 1.5 * y - .5 * y * y * y; }
  case 12: { const double y = tanhR (x); return 1.5 * y - .5 * y * y * y + .25 * y * y; }
  case 13: return std::sin (x);
  case 14: return tanhR (x * 1.8) * .9 + tanhR (x * .4) * .1; } return x; }
struct Drive { double p[2] {}, dx[2] {}, dy[2] {}, lp[2] {}, sh[2] {}; double sc = 0;
  void run (float* L, float* R, int n, int mode, double drv, double bias, double tone, double mix, double sr) { const double G = std::pow (10, drv * 36 / 20), c = 1 - std::exp (-TAU * std::min (tone, sr * .45) / sr), out = 1 / (1 + drv * .35);
    if (mode == 8) { const double hold = 1 + std::floor (drv * drv * 40); for (int i = 0; i < n; i++) { if (++sc >= hold) { sc = 0; sh[0] = L[i]; sh[1] = R[i]; } L[i] = (float) (L[i] * (1 - mix) + sh[0] * mix); R[i] = (float) (R[i] * (1 - mix) + sh[1] * mix); } return; }
    for (int ch = 0; ch < 2; ch++) { float* B = ch ? R : L; double pp = p[ch], ddx = dx[ch], ddy = dy[ch], llp = lp[ch];
      for (int i = 0; i < n; i++) { const double xin = B[i], x = xin * G + bias; const double y0 = (shapeD (mode, (pp + x) * .5) + shapeD (mode, x)) * .5; pp = x; const double y1 = y0 - ddx + .995 * ddy; ddx = y0; ddy = y1; llp += (y1 - llp) * c; B[i] = (float) (xin * (1 - mix) + llp * out * mix); }
      p[ch] = pp; dx[ch] = ddx; dy[ch] = ddy; lp[ch] = llp; } } };
inline double blep (double t, double dt) { if (t < dt) { t /= dt; return t + t - t * t - 1; } if (t > 1 - dt) { t = (t - 1) / dt; return t * t + t + t + 1; } return 0; }
inline double wPh (int m, double a, double p, double mv) { switch (m) {
  case 1: case 2: { const double q = p * (1 + a * 15); return q - std::floor (q); }
  case 3: { const double k = 1 + a * 4; return p < .5 ? .5 * std::pow (2 * p, k) : 1 - .5 * std::pow (2 - 2 * p, k); }
  case 4: { const double k = 1 / (1 + a * 4); return p < .5 ? .5 * std::pow (2 * p, k) : 1 - .5 * std::pow (2 - 2 * p, k); }
  case 5: { const double b = a * 2 - 1, k = b >= 0 ? 1 + b * 4 : 1 / (1 - b * 4); return p < .5 ? .5 * std::pow (2 * p, k) : 1 - .5 * std::pow (2 - 2 * p, k); }
  case 6: { const double k = 1 - a * .95; return p < k ? p / k : 0; }
  case 7: return std::pow (p, 1 + a * 4);
  case 8: return 1 - std::pow (1 - p, 1 + a * 4);
  case 9: { const double b = a * 2 - 1; return b >= 0 ? std::pow (p, 1 + b * 4) : 1 - std::pow (1 - p, 1 - b * 4); }
  case 11: { const double m2 = p < .5 ? 2 * p : 2 - 2 * p; const double q = p + (m2 - p) * a; return q >= 1 ? .99999 : q; }
  case 13: { const double q = p + a * 2 * mv; return q - std::floor (q); }
  case 16: { const double dd = .5 - a * .48; return p < dd ? p * .5 / dd : .5 + (p - dd) * .5 / (1 - dd); } }
  return p; }
inline double wOut (int m, double a, double v, double p, double mv) { switch (m) {
  case 2: { const double h = .5 - .5 * std::cos (TAU * p), k = std::min (1.0, a * 4); return v * (1 - k + k * h); }
  case 10: return p > 1 - a ? -v : v;
  case 12: { const double L = 2 + (1 - a) * (1 - a) * 126; return jround (v * L) / L; }
  case 14: return v * ((1 - a) + a * (mv * .5 + .5));
  case 15: return v * ((1 - a) + a * mv); }
  return v; }
struct Env { int st = 0; double lv = 0; void on() { st = 1; } void off() { if (st) st = 4; }
  double step (int n, double a, double d, double s, double r, double sr) { switch (st) {
    case 1: lv += n / (a * sr); if (lv >= 1) { lv = 1; st = 2; } break;
    case 2: lv = s + (lv - s) * std::exp (-4.6 * n / (d * sr)); if (std::abs (lv - s) < 1e-4) { lv = s; st = 3; } break;
    case 3: lv = s; break;
    case 4: lv *= std::exp (-4.6 * n / (r * sr)); if (lv < 1e-5) { lv = 0; st = 0; } break; } return lv; } };
struct Biq { double b[5] { 1, 0, 0, 0, 0 }, z[8] {};
  void set (int type, double f, double gDb, double q, double sr) { const double A = std::pow (10, gDb / 40), w = TAU * clampd (f, 10, sr * .45) / sr, cw = std::cos (w), sw = std::sin (w); double b0, b1, b2, a0, a1, a2;
    if (type == 1) { const double al = sw / (2 * q); b0 = 1 + al * A; b1 = -2 * cw; b2 = 1 - al * A; a0 = 1 + al / A; a1 = -2 * cw; a2 = 1 - al / A; }
    else if (type == 3 || type == 4) { const double al = sw / (2 * .7071); if (type == 3) { b0 = (1 + cw) / 2; b1 = -(1 + cw); b2 = (1 + cw) / 2; } else { b0 = (1 - cw) / 2; b1 = 1 - cw; b2 = (1 - cw) / 2; } a0 = 1 + al; a1 = -2 * cw; a2 = 1 - al; }
    else { const double al = sw / 2 * std::sqrt (2.0), sA = 2 * std::sqrt (A) * al; if (type == 0) { b0 = A * ((A + 1) - (A - 1) * cw + sA); b1 = 2 * A * ((A - 1) - (A + 1) * cw); b2 = A * ((A + 1) - (A - 1) * cw - sA); a0 = (A + 1) + (A - 1) * cw + sA; a1 = -2 * ((A - 1) + (A + 1) * cw); a2 = (A + 1) + (A - 1) * cw - sA; }
      else { b0 = A * ((A + 1) + (A - 1) * cw + sA); b1 = -2 * A * ((A - 1) + (A + 1) * cw); b2 = A * ((A + 1) + (A - 1) * cw - sA); a0 = (A + 1) - (A - 1) * cw + sA; a1 = 2 * ((A - 1) - (A + 1) * cw); a2 = (A + 1) - (A - 1) * cw - sA; } }
    b[0] = b0 / a0; b[1] = b1 / a0; b[2] = b2 / a0; b[3] = a1 / a0; b[4] = a2 / a0; }
  double run (double x, int c) { const int o = c * 4; const double y = b[0] * x + b[1] * z[o] + b[2] * z[o + 1] - b[3] * z[o + 2] - b[4] * z[o + 3]; z[o + 1] = z[o]; z[o] = x; z[o + 3] = z[o + 2]; z[o + 2] = y; return y; } };
struct SV { double s[4] {}, k = 1.414, a1 = 0, a2 = 0, a3 = 0, lp = 0, bp = 0;
  void set (double f, double k_, double sr) { k = k_; const double g = std::tan (PI_ * clampd (f, 10, sr * .45) / sr); a1 = 1 / (1 + g * (g + k)); a2 = g * a1; a3 = g * a2; }
  double run (double v0, int c) { const int o = c * 2; const double v3 = v0 - s[o + 1], v1 = a1 * s[o] + a2 * v3, v2 = s[o + 1] + a2 * s[o] + a3 * v3; s[o] = 2 * v1 - s[o]; s[o + 1] = 2 * v2 - s[o + 1]; lp = v2; bp = v1; return v0 - k * v1 - v2; } };

struct OscI { int on, uni, lvl, pos, det, bl, wide, pan, w1, w1a, w2, w2a, fms, stk, dm, oct, semi, fine, crs, rt, ph, rnd, rng, um, wt; };
struct LfoI { int sy, div, rate, mode, ph, smo, rise, sh, kt; };
enum FxId { FX_HY = 0, FX_DS, FX_TP, FX_CP, FX_OTT, FX_EQ, FX_FX, NFX };

struct Engine;
struct Voice {
  Engine* E; bool act = false, gate = false; double note = 60, cur = 60, tgt = 60, vel = 1, age = 0; long long t0 = 0;
  double ph[3][MAXU] {}, inc[3][MAXU] {}, gL[3][MAXU] {}, gR[3][MAXU] {}, ud[3][MAXU] {}, ut[3][MAXU] {}; double lvlO[3] { -1, -1, -1 };
  double subPh = 0; Filt f1, f2, f1b, f2b; Drive drA, drB, drP; Env e1, e2, e3;
  double lph[4] {}, lv[4] {}, lraw[4] {}, src[NSRC] {}, md[NP] {};
  double uc = 0, um = 0, nlp[4] {}; SV nsv; double penv = 0, vibPh = 0, drift = 0, dTgt = 0, dCnt = 0, rnd = 0, lvlV = -1, lvlS = -1;
  explicit Voice (Engine* e) : E (e) {}
  void start (double note_, double vel_, bool glide, bool retrig);
  void release() { gate = false; e1.off(); e2.off(); e3.off(); }
  void render (float* oL, float* oR, float* dL, float* dR, int n);
  void osc (int w, double f0, float* OUT, float* RAWO, int n);
  double val (int i) const;
};

struct Engine {
  double sr, rs = 1; double pv[NP] {}, pn[NP] {}; unsigned char isMod[NP] {}; std::vector<std::array<double, 3>> mat; std::vector<int> dsts;
  double mw = 0, pb = 0, bpm = 120; long long clock = 1; double gph[4] {};
  std::unique_ptr<Voice> v0; std::vector<double> held; Voice* lead = nullptr;
  float bO[3][BS * 2] {}, raw[5][BS] {}, bS[BS] {}, bN[BS * 2] {}, bus[8][BS] {}; int busUsed[4] {}; float bL[BS] {}, bR[BS] {}, mxL[BS] {}, mxR[BS] {}, dL[BS] {}, dR[BS] {};
  OscI oscI[3] {}; LfoI lfoP[4] {}; std::vector<double> lsteps[4]; bool lsOn[4] {}; Tab lfoD[4] {}; const float* lfoT[4] {}; const WT* wt[3] {};
  int fxo[NFX] { 0, 1, 2, 3, 4, 5, 6 };
  struct { Biq eq[3]; std::string eqK; SV ottLo, ottHi; double ottEnv[3] {}, ottG[3] {}, ottGt[3] {}; float ob[3][BS * 2] {};
    float hyB[2][8192] {}; int hyW = 0; double hyPh[8] {}, hyR[8] {}, hyRt[8] {}; Drive dsDr; SV dsSv; double cpEnv = 0; Filt flt;
    float tpB[2][8192] {}; int tpW = 0; double tpPh = 0, tpR = 0, tpRt = 0, tpRc = 0, tpLp[2] {}; SV st, st2; double lim = 1; } fx;
  double gr = 1;
  double rr() { rs = std::fmod (rs * 16807, 2147483647.0); return rs / 2147483647; }
  explicit Engine (double sr_) : sr (sr_) { for (int i = 0; i < NP; i++) { pv[i] = PT[i].d; pn[i] = toN (i, pv[i]); }
    v0 = std::make_unique<Voice> (this);
    const char* X[3] = { "a", "b", "c" }; for (int w = 0; w < 3; w++) { const int b = w * 25; OscI& o = oscI[w]; (void) X;
      o.on = b + 0; o.wt = b + 1; o.pos = b + 2; o.lvl = b + 3; o.oct = b + 4; o.semi = b + 5; o.fine = b + 6; o.crs = b + 7; o.uni = b + 8; o.det = b + 9; o.dm = b + 10; o.rng = b + 11; o.um = b + 12; o.bl = b + 13; o.wide = b + 14; o.stk = b + 15; o.ph = b + 16; o.rnd = b + 17; o.w1 = b + 18; o.w1a = b + 19; o.w2 = b + 20; o.w2a = b + 21; o.fms = b + 22; o.pan = b + 23; o.rt = b + 24; }
    for (int l = 0; l < 4; l++) { const int b = l1_sh + l * 9; LfoI& q = lfoP[l]; q.sh = b; q.sy = b + 1; q.div = b + 2; q.rate = b + 3; q.mode = b + 4; q.ph = b + 5; q.smo = b + 6; q.rise = b + 7; q.kt = b + 8; }
    for (int l = 0; l < 4; l++) lfoT[l] = lfot().t[0].data(); for (int w = 0; w < 3; w++) wt[w] = buildWT (0);
    initFx(); refresh(); }
  void initFx() { for (int i = 0; i < 8; i++) fx.hyPh[i] = rr(); }
  void refresh() { for (int w = 0; w < 3; w++) wt[w] = buildWT (wtIdx (pv[oscI[w].wt]));
    for (int l = 0; l < 4; l++) { const int sh = toI (pv[lfoP[l].sh]); if (sh == LFO_DRAW) { if (lsOn[l]) { lfoD[l] = stepsShape (lsteps[l], .15); lfoT[l] = lfoD[l].data(); } else lfoT[l] = lfot().t[0].data(); } else lfoT[l] = lfot().t[std::max (0, std::min (NLFO - 2, sh))].data(); }
    std::fill (std::begin (isMod), std::end (isMod), (unsigned char) 0); dsts.clear(); for (auto& m : mat) { const int d = (int) m[1]; if (! isMod[d]) { isMod[d] = 1; dsts.push_back (d); } } }
  void setParam (int i, double v) { pv[i] = v; pn[i] = toN (i, v); if (PT[i].rf) refresh(); if (i == v_mode) allOff(); }
  // estado completo: v = valores por índice, mat = [fuente, destino, cantidad], ls = dibujos de LFO, fxo = orden de FX (índices)
  void setState (const std::vector<double>& V, const std::vector<std::array<double, 3>>& M, const std::vector<std::vector<double>>& LS, const std::vector<int>& FXO) {
    for (int i = 0; i < NP; i++) pv[i] = PT[i].d; for (int i = 0; i < NP && i < (int) V.size(); i++) { const double x = V[(size_t) i]; if (std::isfinite (x)) pv[i] = clampd (x, PT[i].min, PT[i].max); } for (int i = 0; i < NP; i++) pn[i] = toN (i, pv[i]);
    mat.clear(); for (auto& m : M) { if (mat.size() >= 32) break; const int s = (int) m[0], d = (int) m[1]; if (s > 0 && s < NSRC && d >= 0 && d < NP && PT[d].mod) mat.push_back ({ (double) s, (double) d, m[2] }); }
    for (int l = 0; l < 4; l++) { lsOn[l] = l < (int) LS.size() && ! LS[(size_t) l].empty(); lsteps[l] = lsOn[l] ? std::vector<double> (LS[(size_t) l].begin(), LS[(size_t) l].begin() + (long) std::min<size_t> (64, LS[(size_t) l].size())) : std::vector<double>(); }
    setFxo (FXO); v0->lvlO[0] = v0->lvlO[1] = v0->lvlO[2] = -1; v0->lvlV = v0->lvlS = -1; refresh(); }
  void setFxo (const std::vector<int>& o) { int k = 0; bool used[NFX] {}; for (int x : o) if (x >= 0 && x < NFX && ! used[x]) { used[x] = true; fxo[k++] = x; } for (int x = 0; x < NFX; x++) if (! used[x]) fxo[k++] = x; }
  void noteOn (double n, double vel) { const int mode = toI (pv[v_mode]); Voice& v = *v0; const bool others = ! held.empty(); held.erase (std::remove (held.begin(), held.end(), n), held.end()); held.push_back (n);
    const bool glide = v.act && (pv[v_gm] == 0 || others); const bool retrig = ! (mode == 1 && others && v.gate); v.start (n, vel, glide, retrig); lead = &v; }
  void noteOff (double n) { const int mode = toI (pv[v_mode]); Voice& v = *v0; const bool wasCur = ! held.empty() && held.back() == n; held.erase (std::remove (held.begin(), held.end(), n), held.end());
    if (wasCur) { if (! held.empty()) { const double nn = held.back(); v.start (nn, v.vel, true, mode == 0); } else v.release(); } }
  void tie (double n) { Voice& v = *v0; if (! v.act || ! v.gate) { noteOn (n, .9); return; } held.assign (1, n); v.start (n, v.vel, true, false); lead = &v; }
  void allOff() { held.clear(); if (v0->act) v0->release(); }
  double gv (int i) const { if (! isMod[i]) return pv[i]; const Voice* L = lead; return fromN (i, pn[i] + (L ? L->md[i] : 0)); }
  void process (float* OL, float* OR, int len) {
    for (int off = 0; off < len; off += BS) { const int n = std::min (BS, len - off);
      for (int l = 0; l < 4; l++) { const LfoI& b = lfoP[l]; double hz = pv[b.sy] != 0 ? bpm / 60 / DIVB[std::max (0, std::min (18, toI (pv[b.div])))] : pv[b.rate]; if (pv[b.kt] != 0) hz *= std::pow (2, pv[b.kt] * ((lead ? lead->cur : 48) - 48) / 12); gph[l] = std::fmod (gph[l] + hz * n / sr, 1.0); }
      std::fill (mxL, mxL + BS, 0.f); std::fill (mxR, mxR + BS, 0.f); std::fill (dL, dL + BS, 0.f); std::fill (dR, dR + BS, 0.f);
      if (v0->act) v0->render (mxL, mxR, dL, dR, n);
      fxBlock (mxL, mxR, n); outBlock (mxL, mxR, n);
      for (int i = 0; i < n; i++) { OL[off + i] = mxL[i]; OR[off + i] = mxR[i]; } } }
  void fxBlock (float* L, float* R, int n) { for (int k = 0; k < NFX; k++) { const int id = fxo[k]; static const int ON[NFX] = { hy_on, ds_on, tp_on, cp_on, ott_on, eq_on, fx_on }; if (pv[ON[id]] == 0) continue;
      switch (id) { case FX_HY: hyper (L, R, n); break; case FX_DS: dist (L, R, n); break; case FX_TP: tape (L, R, n); break; case FX_CP: comp (L, R, n); break; case FX_OTT: ott (L, R, n); break; case FX_EQ: eq (L, R, n); break; case FX_FX: fxfilter (L, R, n); break; default: break; } } }
  void outBlock (float* L, float* R, int n) {
    { const double w = gv (st_w); const bool mo = pv[st_mo] != 0; if (mo) { fx.st.set (pv[st_mf], 1.848, sr); fx.st2.set (pv[st_mf], .765, sr); }
      for (int i = 0; i < n; i++) { const double M = ((double) L[i] + R[i]) * .5; double S = ((double) L[i] - R[i]) * .5; if (mo) { S = fx.st.run (S, 0); S = fx.st2.run (S, 0); } S *= w; L[i] = (float) (M + S + dL[i]); R[i] = (float) (M - S + dR[i]); } }
    { const double G = std::pow (10, gv (out_g) / 20); const bool lim = pv[out_lim] != 0; const double rel = std::exp (-1 / (.08 * sr)), ceil_ = .89; double g = fx.lim;
      for (int i = 0; i < n; i++) { double l = L[i] * G, r = R[i] * G; if (lim) { const double pk = std::max (std::abs (l), std::abs (r)); const double tg = pk > ceil_ ? ceil_ / pk : 1; g = tg < g ? tg : g * rel + (1 - rel) * tg; l *= g; r *= g; }
        if (! (l == l)) l = 0; if (! (r == r)) r = 0; L[i] = (float) (l > 1 ? 1 : l < -1 ? -1 : l); R[i] = (float) (r > 1 ? 1 : r < -1 ? -1 : r); }
      fx.lim = g; gr = g; } }
  void eq (float* L, float* R, int n) { char k[256]; std::snprintf (k, sizeof k, "%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f", pv[eq_lt], gv (eq_lg), gv (eq_lf), gv (eq_mg), gv (eq_mf), gv (eq_mq), pv[eq_ht], gv (eq_hg), gv (eq_hf));
    if (fx.eqK != k) { fx.eqK = k; fx.eq[0].set (pv[eq_lt] != 0 ? 3 : 0, gv (eq_lf), gv (eq_lg), 1, sr); fx.eq[1].set (1, gv (eq_mf), gv (eq_mg), gv (eq_mq), sr); fx.eq[2].set (pv[eq_ht] != 0 ? 4 : 2, gv (eq_hf), gv (eq_hg), 1, sr); }
    for (int i = 0; i < n; i++) { double l = L[i], r = R[i]; for (int b = 0; b < 3; b++) { l = fx.eq[b].run (l, 0); r = fx.eq[b].run (r, 1); } L[i] = (float) l; R[i] = (float) r; } }
  void hyper (float* L, float* R, int n) { const int U = toI (pv[hy_uni]); const double rate = gv (hy_rate), det = gv (hy_det), mix = gv (hy_mix), size = gv (hy_size), dmix = gv (hy_dmix); const int M = 8191;
    const double dsz[4] = { .0071 * (.4 + size * 1.6) * sr, .0113 * (.4 + size * 1.6) * sr, .0167 * (.4 + size * 1.6) * sr, .0211 * (.4 + size * 1.6) * sr };
    for (int i = 0; i < n; i++) { fx.hyB[0][fx.hyW] = L[i]; fx.hyB[1][fx.hyW] = R[i]; double wl = 0, wr = 0;
      for (int k = 0; k < U; k++) { fx.hyPh[k] += rate * (1 + k * .137) / sr; if (fx.hyPh[k] >= 1) { fx.hyPh[k] -= 1; fx.hyRt[k] = rr() * 2 - 1; } fx.hyR[k] += (fx.hyRt[k] - fx.hyR[k]) * .0002;
        const double D = (.006 + k * .0013 + det * .0045 * (.5 + .5 * std::sin (TAU * fx.hyPh[k]) + .3 * fx.hyR[k])) * sr; const double rp = fx.hyW - D; const int ri = (int) std::floor (rp); const double fr = rp - ri; const int c = k & 1; const float* b = fx.hyB[c];
        const double y = b[ri & M] + ((double) b[(ri + 1) & M] - b[ri & M]) * fr; const double pn_ = U > 1 ? (double) k / (U - 1) * 2 - 1 : 0; wl += y * (1 - pn_) * .5; wr += y * (1 + pn_) * .5; }
      wl *= 2.0 / U; wr *= 2.0 / U; double l = L[i] * (1 - mix) + wl * mix * 1.2, r = R[i] * (1 - mix) + wr * mix * 1.2;
      if (dmix > 0) { auto tap = [&] (int c, double D) { const double rp = fx.hyW - D; const int ri = (int) std::floor (rp); return (double) fx.hyB[c][ri & M]; }; const double dl = (tap (1, dsz[0]) - tap (1, dsz[2])) * .5, dr = (tap (0, dsz[1]) - tap (0, dsz[3])) * .5; l += dl * dmix; r += dr * dmix; }
      L[i] = (float) l; R[i] = (float) r; fx.hyW = (fx.hyW + 1) & M; } }
  void dist (float* L, float* R, int n) { const int pf = toI (pv[ds_pf]), ft = toI (pv[ds_ft]); const double ff = gv (ds_ff), q = gv (ds_fq);
    auto filt = [&] { fx.dsSv.set (ff, std::max (.05, 2 - q * 1.95), sr); for (int i = 0; i < n; i++) for (int c = 0; c < 2; c++) { float* B = c ? R : L; const double hp = fx.dsSv.run (B[i], c); B[i] = (float) (ft == 0 ? fx.dsSv.lp : ft == 1 ? fx.dsSv.bp * fx.dsSv.k : hp); } };
    if (pf == 1) filt(); fx.dsDr.run (L, R, n, toI (pv[ds_mode]), gv (ds_drv), 0, 20000, gv (ds_mix), sr); if (pf == 2) filt(); }
  void comp (float* L, float* R, int n) { const double thr = gv (cp_thr), rat = pv[cp_rat], at = std::exp (-1 / (pv[cp_att] / 1000 * sr)), re = std::exp (-1 / (pv[cp_rel] / 1000 * sr)), mk = std::pow (10, gv (cp_gain) / 20);
    for (int i = 0; i < n; i++) { const double x = std::max (std::abs ((double) L[i]), std::abs ((double) R[i])); fx.cpEnv = x > fx.cpEnv ? x + (fx.cpEnv - x) * at : x + (fx.cpEnv - x) * re; const double lv = 20 * std::log10 (fx.cpEnv + 1e-9); const double g = lv > thr ? (thr - lv) * (1 - 1 / rat) : 0; const double gg = std::pow (10, g / 20) * mk; L[i] = (float) (L[i] * gg); R[i] = (float) (R[i] * gg); } }
  void fxfilter (float* L, float* R, int n) { fx.flt.run (toI (pv[fx_type]), L, R, n, gv (fx_cut), gv (fx_res), gv (fx_drv), gv (fx_mor), gv (fx_mix), sr); }
  void tape (float* L, float* R, int n) { const double wow = gv (tp_wow), rate = pv[tp_rate], sat = gv (tp_sat), c = 1 - std::exp (-TAU * gv (tp_tone) / sr), G = 1 + sat * 3, on = 1 / std::tanh (G) * .9; const int M = 8191;
    for (int i = 0; i < n; i++) { fx.tpPh = std::fmod (fx.tpPh + rate / sr, 1.0); if (--fx.tpRc <= 0) { fx.tpRc = sr / (rate * 2 + .1); fx.tpRt = rr() * 2 - 1; } fx.tpR += (fx.tpRt - fx.tpR) * (1 / (sr * .25));
      const double D = (.004 + wow * .0032 * (.6 * std::sin (TAU * fx.tpPh) + .4 * fx.tpR)) * sr; const double rp = fx.tpW - D; const int ri = (int) std::floor (rp); const double fr = rp - ri;
      for (int c2 = 0; c2 < 2; c2++) { float* B = c2 ? R : L; float* b = fx.tpB[c2]; b[fx.tpW] = B[i]; double y = b[ri & M] + ((double) b[(ri + 1) & M] - b[ri & M]) * fr; y = std::tanh (y * G) * on; fx.tpLp[c2] += (y - fx.tpLp[c2]) * c; B[i] = (float) fx.tpLp[c2]; }
      fx.tpW = (fx.tpW + 1) & M; } }
  void ott (float* L, float* R, int n) { fx.ottLo.set (120, 1.414, sr); fx.ottHi.set (2500, 1.414, sr);
    const double dep = gv (ott_dep), up = gv (ott_up), dn = gv (ott_dn), t = pv[ott_t], at = std::exp (-1 / ((.001 + t * .02) * sr)), re = std::exp (-1 / ((.03 + t * .4) * sr)), og = std::pow (10, pv[ott_out] / 20);
    const double thD[3] = { -26, -28, -30 }, thU[3] = { -44, -46, -48 }; auto& bands = fx.ob;
    for (int i = 0; i < n; i++) for (int c = 0; c < 2; c++) { const double x = c ? R[i] : L[i]; fx.ottLo.run (x, c); const double lo = fx.ottLo.lp, rest = x - lo; const double hiOut = fx.ottHi.run (rest, c); const double mid = rest - hiOut; bands[0][i + c * BS] = (float) lo; bands[1][i + c * BS] = (float) mid; bands[2][i + c * BS] = (float) hiOut; }
    for (int b = 0; b < 3; b++) { const float* B = bands[b]; double e = fx.ottEnv[b]; for (int i = 0; i < n; i++) { const double x = std::max (std::abs ((double) B[i]), std::abs ((double) B[i + BS])); e = x > e ? x + (e - x) * at : x + (e - x) * re; } fx.ottEnv[b] = e;
      const double lv = 20 * std::log10 (e + 1e-9); double gd = 0; if (lv > thD[b]) gd -= (lv - thD[b]) * .85 * dn; if (lv < thU[b] && lv > -75) gd += std::min ((thU[b] - lv) * .66 * up, 20.0); fx.ottGt[b] = std::pow (10, gd / 20); }
    for (int i = 0; i < n; i++) { double l = 0, r = 0; for (int b = 0; b < 3; b++) { const double gg = fx.ottG[b] + (fx.ottGt[b] - fx.ottG[b]) * (i + 1) / n; l += bands[b][i] * gg; r += bands[b][i + BS] * gg; } L[i] = (float) ((L[i] * (1 - dep) + l * dep) * og); R[i] = (float) ((R[i] * (1 - dep) + r * dep) * og); }
    for (int b = 0; b < 3; b++) fx.ottG[b] = fx.ottGt[b]; }
};

inline double Voice::val (int i) const { return E->isMod[i] ? fromN (i, E->pn[i] + md[i]) : E->pv[i]; }
inline void Voice::start (double note_, double vel_, bool glide, bool retrig) { note = note_; tgt = note_; if (! glide || ! act) cur = note_; vel = vel_; gate = true;
  if (retrig || ! act) { const double* pv = E->pv;
    if (! act || e1.lv < .001) { for (int w = 0; w < 3; w++) { const OscI& I = E->oscI[w]; for (int u = 0; u < MAXU; u++) ph[w][u] = std::fmod (pv[I.ph] + pv[I.rnd] * E->rr(), 1.0); lvlO[w] = -1; }
      subPh = 0; f1.reset(); f2.reset(); f1b.reset(); f2b.reset(); lvlV = lvlS = -1; }
    e1.on(); e2.on(); e3.on(); penv = 1; age = 0; rnd = E->rr() * 2 - 1;
    for (int l = 0; l < 4; l++) { const double m = pv[E->lfoP[l].mode]; if (m != 1) lph[l] = pv[E->lfoP[l].ph]; } }
  act = true; t0 = E->clock++; }
inline void Voice::render (float* oL, float* oR, float* dL, float* dR, int n) {
  Engine& e = *E; const double* pv = e.pv; const double sr = e.sr, dt = n / sr;
  for (int l = 0; l < 4; l++) { const LfoI& b = e.lfoP[l]; double hz = pv[b.sy] != 0 ? e.bpm / 60 / DIVB[std::max (0, std::min (18, toI (pv[b.div])))] : val (b.rate); if (pv[b.kt] != 0) hz *= std::pow (2, pv[b.kt] * (cur - 48) / 12); const int mode = toI (pv[b.mode]); double p;
    if (mode == 1) p = e.gph[l] + pv[b.ph]; else { p = lph[l]; lph[l] += hz * dt; if (mode == 2 && lph[l] > .9999) lph[l] = .9999; }
    p = p - std::floor (p); const float* T = e.lfoT[l]; const double x = p * 256; const int i0 = (int) x; const double f = x - i0; double v = T[i0] + ((double) T[(i0 + 1) & 255] - T[i0]) * f;
    const double sm = pv[b.smo]; if (sm > 0) { const double c = 1 - std::exp (-dt / (sm * sm * .25 + 1e-4)); v = lraw[l] + (v - lraw[l]) * c; } lraw[l] = v;
    const double rise = pv[b.rise]; if (rise > 0) v *= std::min (1.0, age / rise); lv[l] = v; src[1 + l] = v; }
  src[5] = e2.step (n, pv[e2_a], pv[e2_d], pv[e2_s], pv[e2_r], sr);
  src[6] = e3.step (n, pv[e3_a], pv[e3_d], pv[e3_s], pv[e3_r], sr);
  src[7] = vel; src[8] = (note - 60) / 24; src[9] = e.mw; src[10] = pv[m1]; src[11] = pv[m2]; src[12] = pv[m3]; src[13] = pv[m4]; src[14] = rnd;
  dCnt -= n; if (dCnt <= 0) { dCnt = sr * (.15 + e.rr() * .35); dTgt = e.rr() * 2 - 1; } drift += (dTgt - drift) * (1 - std::exp (-dt * 3)); src[15] = drift; src[16] = e1.lv;
  for (int d : e.dsts) md[d] = 0; for (auto& m : e.mat) md[(int) m[1]] += m[2] * src[(int) m[0]];
  age += dt;
  const double gl = val (v_glide); if (gl > .0015) cur += (tgt - cur) * (1 - std::exp (-4.6 * dt / gl)); else cur = tgt;
  vibPh += pv[v_vrate] * dt; const double vib = val (v_vib) * .5 * std::sin (TAU * vibPh);
  const double semis = cur + pv[v_trans] + pv[v_tune] / 100 + vib + drift * val (v_drift) * .12;
  const double f0 = 440 * std::pow (2, (semis - 69) / 12);
  { const double umv = val (v_umov); if (umv > 0) { uc -= n; const double rt = pv[v_urate]; if (uc <= 0) { uc = sr / (rt * 4); for (int w = 0; w < 3; w++) for (int u = 0; u < MAXU; u++) ut[w][u] = e.rr() * 2 - 1; } const double c = 1 - std::exp (-dt * rt * 2.5); for (int w = 0; w < 3; w++) for (int u = 0; u < MAXU; u++) ud[w][u] += (ut[w][u] - ud[w][u]) * c; } um = umv * 14; }
  float* S = e.bS; float* NB = e.bN;
  const bool subOn = pv[sub_on] != 0;
  if (subOn) { const double sl = val (sub_lvl), inc_ = f0 * std::pow (2, pv[sub_oct]) / sr, sd = val (sub_drv); const int sh = toI (pv[sub_sh]); float* R3 = e.raw[3]; double p = subPh; const double l0 = lvlS < 0 ? sl : lvlS; const double sn = sd > 0 ? 1 / tanhR (1 + sd * 4) : 1;
    for (int i = 0; i < n; i++) { double v; switch (sh) { case 0: v = std::sin (TAU * p); break; case 1: v = tanhR (3 * std::sin (TAU * p)) * 1.005; break; case 2: v = p < .25 ? 4 * p : p < .75 ? 2 - 4 * p : 4 * p - 4; break;
        case 3: v = (1 - 2 * p) + blep (p, inc_); break; case 4: { v = (p < .5 ? 1 : -1) + blep (p, inc_); double t2 = p + .5; if (t2 >= 1) t2 -= 1; v -= blep (t2, inc_); break; }
        default: { v = (p < .25 ? 1 : -1) + blep (p, inc_); double t2 = p + .75; if (t2 >= 1) t2 -= 1; v -= blep (t2, inc_); v = (v + .5) * .85; } }
      R3[i] = (float) v; if (sd > 0) v = tanhR (v * (1 + sd * 4)) * sn; S[i] = (float) (v * (l0 + (sl - l0) * (i + 1) / n)); p += inc_; if (p >= 1) p -= 1; }
    subPh = p; lvlS = sl; } else { std::fill (S, S + BS, 0.f); std::fill (e.raw[3], e.raw[3] + BS, 0.f); }
  const bool nOn = pv[n_on] != 0;
  if (nOn) { const double lvn = val (n_lvl), col = val (n_col), pit = val (n_pit), wd = val (n_wide); float* R4 = e.raw[4]; const double cD = 1 - std::exp (-TAU * 500 / sr), cB = 1 - std::exp (-TAU * 2500 / sr);
    const double fq = std::min (sr * .45, f0 * pv[n_harm]); const double k = std::max (.04, 2 - pit * 1.96); nsv.set (fq, k, sr); const double pg = 3 / std::sqrt (k);
    for (int i = 0; i < n; i++) { const double m = e.rr() * 2 - 1; R4[i] = (float) m; for (int c = 0; c < 2; c++) { const double w = m * (1 - wd) + (e.rr() * 2 - 1) * wd; nlp[c] += (w - nlp[c]) * cD; nlp[c + 2] += (w - nlp[c + 2]) * cB; const double dark = nlp[c], bright = w - nlp[c + 2]; double x = col < .5 ? dark + (w - dark) * col * 2 : w + (bright - w) * (col - .5) * 2;
        if (pit > 0) { nsv.run (x, c); x = x * (1 - pit) + nsv.bp * k * pg * pit; } NB[i + c * BS] = (float) (x * lvn * .5); } } }
  else { std::fill (NB, NB + BS * 2, 0.f); std::fill (e.raw[4], e.raw[4] + BS, 0.f); }
  for (int w = 0; w < 3; w++) { if (pv[e.oscI[w].on] != 0) osc (w, f0, e.bO[w], e.raw[w], n); else { std::fill (e.bO[w], e.bO[w] + BS * 2, 0.f); std::fill (e.raw[w], e.raw[w] + BS, 0.f); } }
  auto& B = e.bus; for (auto& b : B) std::fill (b, b + BS, 0.f); int* used = e.busUsed; used[0] = used[1] = used[2] = used[3] = 0;
  for (int w = 0; w < 3; w++) { if (pv[e.oscI[w].on] == 0) continue; const int r = std::max (0, std::min (3, toI (pv[e.oscI[w].rt]))); float* bl = B[r * 2]; float* br = B[r * 2 + 1]; const float* o = e.bO[w]; used[r] = 1; for (int i = 0; i < n; i++) { bl[i] += o[i]; br[i] += o[i + BS]; } }
  const bool subDo = subOn && pv[sub_do] != 0, nDo = nOn && pv[n_do] != 0;
  if (subOn && ! subDo) { const int r = std::max (0, std::min (3, toI (pv[sub_rt]))); float* bl = B[r * 2]; float* br = B[r * 2 + 1]; used[r] = 1; const double p = val (sub_pan), gl_ = std::cos ((p + 1) * PI_ / 4) * 1.4142, gr_ = std::sin ((p + 1) * PI_ / 4) * 1.4142; for (int i = 0; i < n; i++) { bl[i] = (float) (bl[i] + S[i] * gl_); br[i] = (float) (br[i] + S[i] * gr_); } }
  if (nOn && ! nDo) { const int r = std::max (0, std::min (3, toI (pv[n_rt]))); float* bl = B[r * 2]; float* br = B[r * 2 + 1]; used[r] = 1; for (int i = 0; i < n; i++) { bl[i] += NB[i]; br[i] += NB[i + BS]; } }
  const bool f1on = pv[f1_on] != 0, f2on = pv[f2_on] != 0, dOn = pv[d_on] != 0, dPre = pv[d_pos] == 0;
  auto cutOf = [&] (int cut, int key, int env) { return val (cut) * std::pow (2, pv[key] * (cur - 60) / 12 + val (env) * 7 * src[5]); };
  auto runF1 = [&] (Filt& f, float* bL, float* bR) { f.run (toI (pv[f1_type]), bL, bR, n, cutOf (f1_cut, f1_key, f1_env), val (f1_res), val (f1_drv), val (f1_mor), val (f1_mix), sr); };
  auto runF2 = [&] (Filt& f, float* bL, float* bR) { f.run (toI (pv[f2_type]), bL, bR, n, cutOf (f2_cut, f2_key, f2_env), val (f2_res), val (f2_drv), val (f2_mor), val (f2_mix), sr); };
  auto drv = [&] (Drive& d, float* bL, float* bR) { d.run (bL, bR, n, toI (pv[d_mode]), val (d_drv), val (d_bias), val (d_tone), val (d_mix), sr); };
  if (used[0]) { if (dOn && dPre) drv (drA, B[0], B[1]); if (f1on) runF1 (f1, B[0], B[1]); if (f2on) runF2 (f2, B[0], B[1]); }
  if (used[1]) { if (dOn && dPre) drv (drB, B[2], B[3]); if (f1on) runF1 (f1b, B[2], B[3]); }
  if (used[2]) { if (f2on) runF2 (f2b, B[4], B[5]); }
  float* L = e.bL; float* R = e.bR; for (int i = 0; i < n; i++) { L[i] = (float) ((double) B[0][i] + B[2][i] + B[4][i]); R[i] = (float) ((double) B[1][i] + B[3][i] + B[5][i]); }
  if (dOn && ! dPre) drv (drP, L, R);
  const double a = pv[e1_a], dd = pv[e1_d], s = pv[e1_s], r = pv[e1_r];
  const double vg = (1 - pv[v_vel] * (1 - vel)); const double vl = val (v_lvl); const double v0 = lvlV < 0 ? vl : lvlV; lvlV = vl;
  const float* DL = B[6]; const float* DR = B[7]; const double sp = subDo ? val (sub_pan) : 0, sgl = std::cos ((sp + 1) * PI_ / 4) * 1.4142, sgr = std::sin ((sp + 1) * PI_ / 4) * 1.4142;
  for (int i = 0; i < n; i++) { const double lvv = e1.step (1, a, dd, s, r, sr) * vg * (v0 + (vl - v0) * (i + 1) / n); oL[i] = (float) (oL[i] + ((double) L[i] + DL[i]) * lvv); oR[i] = (float) (oR[i] + ((double) R[i] + DR[i]) * lvv);
    if (subDo || nDo) { const double sv = subDo ? S[i] : 0; dL[i] = (float) (dL[i] + (sv * sgl + (nDo ? NB[i] : 0)) * lvv); dR[i] = (float) (dR[i] + (sv * sgr + (nDo ? NB[i + BS] : 0)) * lvv); } }
  if (e1.st == 0) act = false; }
inline void Voice::osc (int w, double f0, float* OUT, float* RAWO, int n) {
  Engine& e = *E; const double* pv = e.pv; const double sr = e.sr; const OscI& I = e.oscI[w];
  const int U = std::max (1, std::min (MAXU, toI (pv[I.uni]))); const double lvl = val (I.lvl), pos = val (I.pos), det = val (I.det), bl = val (I.bl), wide = val (I.wide), pan = val (I.pan); const bool hz = pv[I.dm] == 1; const int stk = toI (pv[I.stk]);
  const int m1_ = toI (pv[I.w1]); const double a1 = m1_ ? val (I.w1a) : 0; const int m2_ = toI (pv[I.w2]); const double a2 = m2_ ? val (I.w2a) : 0; const float* MV = e.raw[std::max (0, std::min (4, toI (pv[I.fms])))];
  const double fo = f0 * std::pow (2, pv[I.oct] + (pv[I.semi] + val (I.crs) + val (I.fine) / 100) / 12);
  double* ph_ = ph[w]; double* inc_ = inc[w]; double* gL_ = gL[w]; double* gR_ = gR[w]; const double* ud_ = ud[w];
  const double dc = det * det * pv[I.rng] * 70.71; const int um2 = toI (pv[I.um]); double wsum = 0, fmax = fo;
  const double oG = bl <= .5 ? bl * 2 : 1, cG = bl <= .5 ? 1 : 1 - (bl - .5) * 1.3; const int half = U >> 1;
  for (int u = 0; u < U; u++) { double dd = U == 1 ? 0 : (double) u / (U - 1) * 2 - 1;
    if (um2 == 1) dd = sgn (dd) * std::pow (std::abs (dd), 1.5); else if (um2 == 2) dd = dd * std::abs (dd); else if (um2 == 3) dd = sgn (dd) * std::sqrt (std::abs (dd)); else if (um2 == 4 && U > 1) dd = urnd()[(size_t) u];
    double f = hz ? fo + dd * det * det * 12 * std::pow (2, pv[I.oct]) : fo * std::pow (2, dd * dc / 1200);
    if (stk && U > 1 && u % 2 == 1) { const int k = (u >> 1) & 1; f *= stk == 1 ? 2 : stk == 2 ? .5 : stk == 3 ? (k ? .5 : 2) : stk == 4 ? 1.4983 : (k ? 2.9966 : 2); }
    if (um != 0) f *= std::pow (2, ud_[u] * um / 1200); inc_[u] = f / sr; if (f > fmax) fmax = f;
    const bool center = U == 1 || (U % 2 ? u == (U - 1) / 2 : (u == half || u == half - 1)); const double g = U == 1 ? 1 : center ? cG : oG; wsum += g * g;
    double side = 0; if (U > 1 && ! (U % 2 && u == (U - 1) / 2)) { const int j = u < half ? u : U - 1 - u; side = (j % 2 ? -1 : 1) * (u < half ? 1 : -1); if (U % 2 == 0 && (u == half || u == half - 1) && U == 2) side = u ? -1 : 1; }
    const double p = clampd (side * wide + pan, -1, 1), ang = (p + 1) * PI_ / 4; gL_[u] = g * std::cos (ang) * 1.4142; gR_[u] = g * std::sin (ang) * 1.4142; }
  const double norm = lvl / std::sqrt (std::max (1.0, wsum)), rn = .5 / std::sqrt (std::max (1.0, wsum));
  double mult = 1; { const int ms[2] = { m1_, m2_ }; const double as[2] = { a1, a2 }; for (int q = 0; q < 2; q++) { const int m = ms[q]; const double a = as[q]; if (m == 1 || m == 2) mult *= 1 + a * 15; else if (m == 13) mult *= 1 + a * 6; else if (m > 2 && m != 12) mult *= 1 + a * 1.5; } }
  const double maxH = sr * .45 / (fmax * mult); int mip = (int) std::ceil (std::log2 ((N / 2) / std::max (1.0, maxH))); mip = std::max (0, std::min (NMIP - 1, mip));
  const float* T = e.wt[w]->mips[mip].data(); const double fp = clampd (pos, 0, 1) * (NF - 1); const int fr = (int) std::min ((double) NF - 2, std::floor (fp)); const double ff = fp - fr; const int b0 = fr * N1, b1 = b0 + N1;
  const double lv0 = lvlO[w] < 0 ? norm : lvlO[w]; lvlO[w] = norm;
  const bool plain = ! m1_ && ! m2_; const int o1 = WOUT[std::max (0, std::min (16, m1_))], o2 = WOUT[std::max (0, std::min (16, m2_))];
  for (int i = 0; i < n; i++) { double l = 0, r = 0; const double mv = MV[i];
    for (int u = 0; u < U; u++) { const double p = ph_[u]; double q = p; if (! plain) { if (m1_) q = wPh (m1_, a1, q, mv); if (m2_) q = wPh (m2_, a2, q, mv); }
      const double xi = q * N; const int i0 = (int) xi; const double fx_ = xi - i0; const double c0 = T[b0 + i0], c1 = T[b1 + i0]; const double va = c0 + ((double) T[b0 + i0 + 1] - c0) * fx_, vb = c1 + ((double) T[b1 + i0 + 1] - c1) * fx_; double v = va + (vb - va) * ff;
      if (o1) v = wOut (m1_, a1, v, p, mv); if (o2) v = wOut (m2_, a2, v, p, mv);
      l += v * gL_[u]; r += v * gR_[u]; double pn_ = p + inc_[u]; if (pn_ >= 1) pn_ -= 1; ph_[u] = pn_; }
    const double g = lv0 + (norm - lv0) * (i + 1) / n; OUT[i] = (float) (l * g); OUT[i + BS] = (float) (r * g); RAWO[i] = (float) ((l + r) * rn); } }

} // namespace rz
