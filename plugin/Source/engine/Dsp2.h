// Paulstretch, EQ3, filtro enrutable, estructuras de voz/canal/granos/LFO y utilidades del G-Glitch — traducción directa de la web.
#pragma once
#include "Dsp1.h"
namespace mg {
static const int PSM = (1 << 20) - 1;
struct PStretch {
  int N = 0; std::vector<float> inb[2]; double w = 0, rp = 0; int oh = 0, cnt = 0, hop = 1; double oL = 0, oR = 0; Rng rng { 5551212 }; std::vector<double> acc[2]; bool hasAcc = false; int js = -1, tick = 0, st = 0, base = 0, lg = 0, per = 0, period = 1;
  std::vector<double> re, im, win, wr, wi; std::vector<int32_t> br;
  PStretch() { inb[0].assign ((size_t) PSM + 1, 0.f); inb[1].assign ((size_t) PSM + 1, 0.f); }
  void clear() { std::fill (inb[0].begin(), inb[0].end(), 0.f); std::fill (inb[1].begin(), inb[1].end(), 0.f); if (hasAcc) { std::fill (acc[0].begin(), acc[0].end(), 0.0); std::fill (acc[1].begin(), acc[1].end(), 0.0); } cnt = 0; js = -1; oL = oR = 0; rp = w - N; }
  void setN (int n) { if (n == N) return; N = n; hop = n >> 2; const int h = n >> 1; re.assign ((size_t) n, 0); im.assign ((size_t) n, 0); win.assign ((size_t) n, 0); wr.assign ((size_t) h, 0); wi.assign ((size_t) h, 0); br.assign ((size_t) n, 0);
    for (int i = 0; i < n; i++) win[(size_t) i] = 0.5 - 0.5 * std::cos (TAU * i / n); for (int k = 0; k < h; k++) { wr[(size_t) k] = std::cos (TAU * k / n); wi[(size_t) k] = -std::sin (TAU * k / n); }
    int L = 0; while ((1 << L) < n) L++; lg = L; for (int i = 0; i < n; i++) { int x = i, y = 0; for (int b = 0; b < L; b++) { y = (y << 1) | (x & 1); x >>= 1; } br[(size_t) i] = y; }
    per = 2 * L + 3; period = std::max (1, (int) std::floor ((double) hop / (2 * per)));
    acc[0].assign ((size_t) 2 * n, 0); acc[1].assign ((size_t) 2 * n, 0); hasAcc = true; oh = 0; cnt = 0; js = -1; rp = w - n; }
  void perm (std::vector<double>& a, std::vector<double>& b) { for (int i = 0; i < N; i++) { const int j = br[(size_t) i]; if (j > i) { std::swap (a[(size_t) i], a[(size_t) j]); std::swap (b[(size_t) i], b[(size_t) j]); } } }
  void stage (std::vector<double>& a, std::vector<double>& b, int sz) { const int hs = sz >> 1, stp = N / sz; for (int i = 0; i < N; i += sz) for (int j = 0, k = 0; j < hs; j++, k += stp) { const int p = i + j, q = p + hs; const double tr = a[(size_t) q] * wr[(size_t) k] - b[(size_t) q] * wi[(size_t) k], ti = a[(size_t) q] * wi[(size_t) k] + b[(size_t) q] * wr[(size_t) k]; a[(size_t) q] = a[(size_t) p] - tr; b[(size_t) q] = b[(size_t) p] - ti; a[(size_t) p] += tr; b[(size_t) p] += ti; } }
  void unit() { const int c = js / per, u = js % per;
    if (u == 0) { const auto& ib = inb[c]; for (int i = 0; i < N; i++) { re[(size_t) i] = ib[(size_t) ((st + i) & PSM)] * win[(size_t) i]; im[(size_t) i] = 0; } perm (re, im); }
    else if (u <= lg) stage (re, im, 2 << (u - 1));
    else if (u == lg + 1) { const int h = N >> 1; for (int k = 1; k < h; k++) { const double m = std::sqrt (re[(size_t) k] * re[(size_t) k] + im[(size_t) k] * im[(size_t) k]), ph = rng.next() * TAU, cr = m * std::cos (ph), ci = m * std::sin (ph); re[(size_t) k] = cr; im[(size_t) k] = ci; re[(size_t) (N - k)] = cr; im[(size_t) (N - k)] = -ci; } re[0] = 0; im[0] = 0; re[(size_t) h] = 0; im[(size_t) h] = 0; perm (im, re); }
    else if (u <= 2 * lg + 1) stage (im, re, 2 << (u - lg - 2));
    else { auto& a = acc[c]; const int M = 2 * N - 1; const double sc = 1.56 / N; const int b0 = base; for (int i = 0; i < N; i++) a[(size_t) ((b0 + i) & M)] += re[(size_t) i] * win[(size_t) i] * sc; }
    if (++js >= 2 * per) js = -1; }
  void step (double xl, double xr, double stretch, bool frz) { if (! frz) { inb[0][(size_t) (toI32 (w) & PSM)] = (float) xl; inb[1][(size_t) (toI32 (w) & PSM)] = (float) xr; w++; }
    const int M = 2 * N - 1; oL = acc[0][(size_t) oh]; oR = acc[1][(size_t) oh]; acc[0][(size_t) oh] = 0; acc[1][(size_t) oh] = 0; oh = (oh + 1) & M;
    if (++cnt >= hop) { cnt = 0; st = (int) std::floor (rp); base = (oh + hop) & M; js = 0; tick = 0;
      if (! frz) { rp += hop / stretch; if (w - rp > PSM + 1 - 8192 || rp + N > w) rp = w - N; } }
    if (js >= 0) { if (tick % period == 0) unit(); tick++; } }
};
struct EQ3 { Biquad ls, pk, hs; double y = 0;
  void run (double x) { ls.tick (x); pk.tick (ls.y1); hs.tick (pk.y1); y = hs.y1; }
  void update (double fL, double fM, double fH, double gL, double gM, double gH, double sr) { ls.lowShelf (fL, sr, gL); pk.peaking (fM, sr, gM); hs.highShelf (fH, sr, gH); }
  double process (double x) { return hs.process (pk.process (ls.process (x))); } };
struct RFilter {
  double sr, st[2][4] {}, o[4] {}, mode[4] = { 1, 0, 0, 0 }, enabled = 0, mix = 1, slope = 0, oL = 0, oR = 0, z; int on = 0, tType = 0, tSlope = 0; double res = 0, drive = 0, tMix = 1, k = 2, a = 0, b = 0, c = 0, sx = 0;
  explicit RFilter (double s) : sr (s) { z = 1 - std::exp (-1 / (sr * 0.015)); }
  void configure (double on_, double type, double slope_, double cut, double res_, double drive_, double mix_) { on = on_ >= 1 ? 1 : 0; tType = (int) clamp (toI32 (type), 0, 3); tSlope = slope_ >= 1 ? 1 : 0; cut = clamp (cut, 20, sr * 0.45); res = clamp (res_, 0, 0.9); drive = clamp (drive_, 0, 1); tMix = clamp (mix_, 0, 1);
    const double g = std::tan (PI * cut / sr); k = 2 - 1.8 * res; a = 1 / (1 + g * (g + k)); b = g * a; c = g * b; }
  inline void section (double* s, int p) { const double x = sx, v3 = x - s[p + 1], v1 = a * s[p] + b * v3, v2 = s[p + 1] + b * s[p] + c * v3; s[p] = 2 * v1 - s[p]; s[p + 1] = 2 * v2 - s[p + 1]; const double hp = x - k * v1 - v2; o[0] = v2; o[1] = hp; o[2] = k * v1; o[3] = hp + v2; }
  void run (double left, double right) { enabled += (on - enabled) * z; mix += (tMix - mix) * z; slope += (tSlope - slope) * z; for (int j = 0; j < 4; j++) mode[j] += ((j == tType ? 1 : 0) - mode[j]) * z;
    if (! on && enabled < 1e-12) { oL = left; oR = right; return; }
    for (int ch = 0; ch < 2; ch++) { const double dry = ch ? right : left; double x = dry; if (drive > 1e-7) { const double sat = std::tanh (x * (1 + drive * 6)) / std::tanh (1 + drive * 6); x += (sat - x) * drive; }
      double* s = st[ch]; sx = x; section (s, 0); const double f = o[0] * mode[0] + o[1] * mode[1] + o[2] * mode[2] + o[3] * mode[3]; sx = f; section (s, 2); const double s2 = o[0] * mode[0] + o[1] * mode[1] + o[2] * mode[2] + o[3] * mode[3];
      const double wet = f + (s2 - f) * slope, out = dry + (wet - dry) * enabled * mix; if (ch) oR = out; else oL = out; } }
};
struct MVoice { double note = -1; double gate = 0, env = 0, vel = 1, freq = 0, bin = 0, ph = 0, fmph = 0, dph = 0, lfo, panPh = 0, rvPh = 0, crN = -1, crF = 440, crM = 0, crPh = 0, crLf = 0, crB = -1, crQ = 128, crL = 0, crR = 0, panS = 0, downPh = 0, held = 0, heldR = 0, gl = 0, gr = 0, tL = 1, tR = 1, mixD = 0, age = 0, mod = 0; EQ3 eq;
  explicit MVoice (int i) : lfo (i / 6.0) {} };
struct FxCh { double ei = 0, eo = 0, ag = 1; Biquad lp, hp; double f1 = 0, f2 = 0, smooth = 0, prev = 0, dc = 0, last = 0; std::vector<float> stutter = std::vector<float> (4096, 0.f); int idx = 0; double active = 0, remain = 0;
  double px[6] {}, py[6] {}, lastP = 0; std::vector<float> fdl = std::vector<float> (4096, 0.f); int fw = 0; double ap = 0, out = 0, inp = 0, dph = 0; };
struct Gran { double fill = 0; int side = 0; std::vector<float> rbL = std::vector<float> (RING, 0.f), rbR = std::vector<float> (RING, 0.f); int w = 0; std::vector<float> ov = std::vector<float> (256, 0.f); std::vector<float> usL, usR; int usN = 0; double clock = 0;
  uint8_t act[NG] {}; double pos[NG] {}; float rate[NG] {}; int32_t age[NG] {}, len[NG] {}; float aL[NG] {}, aR[NG] {}; uint8_t src[NG] {}; float pan[NG] {}; int32_t dly[NG] {};
  float L[128] {}, R[128] {}; double gain = 0, hold = 0, hL = 0, hR = 0; };
struct HLfo { int target = -1; float tab[64] {}; double sync = 1, rate = 3, hz = 0.5, depth = 0, glide = 1, ph = 0, val = 0, out = -1e9, rr = 0, steps = 16, pp = 0, n0 = 0, n0ok = 0; uint8_t lk[64] {}; float lv[64] {}; double lo = -1, hi = 1, sq = 0, sqN = 0; int32_t sqR[64] {}; uint8_t sqV[64] {}; double sqSeed = 0; };

// ---- G-Glitch / batería: constantes y utilidades enteras (mismo azar que la web) ----
static const int GG_TOPN = 20, GD_MACHN = 47;
static const int GDKN = 31, GDSF = 29, GDST = 64, GDTR = 8, GDH = 1 + GDTR, GDPL = GDH + GDTR * GDST * GDSF, GDP = 32; static const double GDO = 0.17;
static const double GDDIV[6] = { 1, 0.5, 0.25, 0.125, 1.0 / 3, 1.0 / 6 }; static const int GDHQ[8] = { 1, 2, 3, 4, 6, 8, 12, 16 }, GDRATE[10] = { 1, 2, 3, 4, 6, 8, 12, 16, 24, 32 }; static const double GDDT[7] = { 0.25, 0.5, 0.75, 1, 1.5, 1.0 / 3, 2.0 / 3 }; static const int GDMR[7] = { 1, 2, 4, 8, 16, 32, 0 }, GDVB[4] = { 1153, 1559, 1931, 2399 };
// GDKP: [id, min, max, def] (para setDKit y sus límites)
struct GDKPDef { const char* id; double min, max, def; };
static const GDKPDef GDKP[GDKN] = { { "m", 0, 46, 0 }, { "note", 12, 108, 48 }, { "dec", 3, 2000, 180 }, { "bur", 1, 16, 1 }, { "harm", 1, 16, 1 }, { "h2", 1, 16, 2 }, { "cx", 0, 1, 0.3 }, { "col", 0, 1, 0.5 }, { "swp", -1, 1, 0 }, { "env", 0, 1, 1 }, { "flt", 0, 3, 3 }, { "cut", 40, 18000, 8000 },
  { "res", 0, 1, 0.2 }, { "drv", 0, 1, 0.15 }, { "bits", 2, 16, 16 }, { "seed", 0, 999, 0 }, { "rnd", 0, 1, 0 }, { "lvl", 0, 4, 0.8 }, { "pan", -1, 1, 0 }, { "vrb", 0, 1, 0 }, { "dly", 0, 1, 0 }, { "chk", 0, 4, 0 }, { "mute", 0, 1, 0 },
  { "gl", 0, 20, 0 }, { "gla", 0, 1.5, 0.7 }, { "gld", 2, 120, 12 }, { "glo", 0, 4, 2 }, { "mfx", 0, 1, 0 }, { "body", 0, 1, 0 }, { "bhold", 0, 0.4, 0 }, { "boct", -3, 3, 0 } };
static const int GGMK = 4, GGV = 24, GGP = 16, GGS = 40, GGN = 32, GGCAP = 1 << 16, GGCM = GGCAP - 1, GGCB = 4096, GGCBM = GGCB - 1, GGT = 6 + GGN * 3;
static const double GGDIV[10] = { 4, 2, 1, 0.5, 0.25, 0.125, 0.0625, 2.0 / 3, 1.0 / 3, 1.0 / 6 };
static const double GG_FORM[5][2] = { { 730, 1090 }, { 270, 2290 }, { 300, 870 }, { 530, 1840 }, { 660, 1720 } };
inline uint32_t ggHash (double n) { int32_t x = toI32 (n); x = imul (x ^ (int32_t) ((uint32_t) x >> 16), 0x45d9f3b); x = imul (x ^ (int32_t) ((uint32_t) x >> 16), 0x45d9f3b); return (uint32_t) (x ^ (int32_t) ((uint32_t) x >> 16)); }
inline double gg01 (double n) { return ggHash (n) / 4294967296.0; }
struct GRng { uint32_t x; explicit GRng (double seed) { x = ggHash (seed); if (! x) x = 1; } double next() { uint32_t v = x; v ^= v << 13; v ^= v >> 17; v ^= v << 5; x = v; return x / 4294967296.0; } };
template <class C> inline void ggBiq (C& c, int o, int type, double f, double q, double sr) { const double w0 = TAU * f / sr, cs = std::cos (w0), sn = std::sin (w0); double b0, b1, b2; const double al = sn / (2 * (type == 2 ? q : std::pow (10.0, q / 20)));
  if (type == 0) { b0 = (1 - cs) / 2; b1 = 1 - cs; b2 = b0; } else if (type == 1) { b0 = (1 + cs) / 2; b1 = -(1 + cs); b2 = b0; } else { b0 = al; b1 = 0; b2 = -al; }
  const double a0 = 1 + al; c[o] = b0 / a0; c[o + 1] = b1 / a0; c[o + 2] = b2 / a0; c[o + 3] = -2 * cs / a0; c[o + 4] = (1 - al) / a0; }
inline double ggBlep (double t, double dt) { if (t < dt) { t /= dt; return t + t - t * t - 1; } if (t > 1 - dt) { t = (t - 1) / dt; return t * t + t + t + 1; } return 0; }
inline double ggOsc (int w, double p, double dt) { if (w == 0) return std::sin (TAU * p); if (w == 1) return 2 * p - 1 - ggBlep (p, dt); if (w == 2) return 1 - 4 * std::abs (p - 0.5); double s = p < 0.5 ? 1 : -1; s += ggBlep (p, dt); double q = p + 0.5; if (q >= 1) q -= 1; return s - ggBlep (q, dt); }
template <class O> inline void ggPan (double p, O& o, int k) { const double x = (clamp (p, -1, 1) + 1) * 0.25 * PI; o[k] = std::cos (x); o[k + 1] = std::sin (x); }
static const int GQAB[9][2] = { { 1, 2 }, { 2, 2 }, { 1, 3 }, { 2, 3 }, { 3, 3 }, { 1, 4 }, { 2, 4 }, { 3, 4 }, { 4, 4 } };
inline double gqH (double seed, double idx, double salt) { return gg01 (seed * 1000003 + idx * 7919 + salt * 104729 + 31); }
}
