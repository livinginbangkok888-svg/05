// DISTORTION (15 modos, filtro pre/post) + HYPER / DIMENSION: sustituyen al Drive antiguo en la ranura "Distortion" del rack
// (Pad, Grains, G-Glitch, Arp, Chops, Vocoder y cada pista de batería). Traducción 1:1 de la web (DsHy / dhCoef / dsShape).
#pragma once
#include "Core.h"
#include <vector>
namespace mg {
inline double dsTanh (double x) { if (x > 4) return 1; if (x < -4) return -1; const double x2 = x * x; return x * (27 + x2) / (27 + 9 * x2); }
inline double dsShape (int m, double x) { switch (m) {
  case 0: return dsTanh (x + 0.08) - 0.0798;
  case 1: { x = x > 1.5 ? 1.5 : x < -1.5 ? -1.5 : x; return x - x * x * x / 6.75; }
  case 2: return x > 1 ? 1 : x < -1 ? -1 : x;
  case 3: return x > 0 ? dsTanh (x) : dsTanh (x * 0.3) * 0.55;
  case 4: return x > 0 ? 1 - std::exp (-x) : -(1 - std::exp (x * 0.6)) * 0.7;
  case 5: { double u = (x + 1) * 0.25; u = u - std::floor (u); return 1 - 4 * std::abs (u - 0.5); }
  case 6: return std::sin (x * 1.5707963);
  case 7: { const double y = x > 1 ? 1 : x < -1 ? -1 : x; return y * std::abs (y); }
  case 8: return x > 1 ? 1 : x < -1 ? -1 : x;
  case 9: return x > 0 ? dsTanh (x * 1.4) : dsTanh (x * 0.6) * 0.8;
  case 10: return dsTanh (std::abs (x)) * 1.6 - 0.5;
  case 11: { const double y = dsTanh (x); return 1.5 * y - 0.5 * y * y * y; }
  case 12: { const double y = dsTanh (x); return 1.5 * y - 0.5 * y * y * y + 0.25 * y * y; }
  case 13: return std::sin (x);
  case 14: return dsTanh (x * 1.8) * 0.9 + dsTanh (x * 0.4) * 0.1; } return x; }
// coeficientes por bloque a partir de los parámetros de la instancia (S); devuelve si hay algo activo
inline int dhCoef (const double* S, double sr, double* K) { const double dr = S[I::drive]; K[0] = dr < 1e-4 ? 0 : S[I::dsmix] * std::min (1.0, dr * 10); K[1] = std::pow (10.0, dr * 36 / 20); K[2] = 1 / (1 + dr * 0.35); K[3] = 1 - std::exp (-TAU * std::min (20000.0, sr * 0.45) / sr);
  K[4] = clamp (jround (S[I::dsmode]), 0, 14); K[5] = 1 + std::floor (dr * dr * 40); K[6] = clamp (jround (S[I::dspf]), 0, 2); K[7] = clamp (jround (S[I::dsft]), 0, 2);
  const double kk = std::max (0.05, 2 - S[I::dsfq] * 1.95), g = std::tan (PI * clamp (S[I::dsff], 10, sr * 0.45) / sr); K[11] = kk; K[8] = 1 / (1 + g * (g + kk)); K[9] = g * K[8]; K[10] = g * K[9];
  K[12] = S[I::hymix]; K[13] = clamp (jround (S[I::hyuni]), 2, 7); K[14] = S[I::hyrate]; K[15] = S[I::hydet]; K[16] = S[I::hydmix]; const double z = (0.4 + S[I::hysize] * 1.6) * sr; K[17] = 0.0071 * z; K[18] = 0.0113 * z; K[19] = 0.0167 * z; K[20] = 0.0211 * z;
  return (K[0] > 0 ? 1 : 0) | (K[12] > 0 || K[16] > 0 ? 2 : 0); }
struct DsHy { double sr, p[2] {}, dx[2] {}, dy[2] {}, lp[2] {}, sh[2] {}, sc = 0, sv[4] {}; std::vector<float> hb0, hb1; int hw = 0; double ph[8] {}, hr[8] {}, ht[8] {}, rs, oL = 0, oR = 0;
  DsHy (double sr_, double seed) : sr (sr_), rs (seed) { for (int i = 0; i < 8; i++) ph[i] = rr(); }
  double rr() { rs = std::fmod (rs * 16807, 2147483647.0); return rs / 2147483647; }
  double flt (const double* K, double x, int c) { const int o = c * 2; const double v3 = x - sv[o + 1], v1 = K[8] * sv[o] + K[9] * v3, v2 = sv[o + 1] + K[9] * sv[o] + K[10] * v3; sv[o] = 2 * v1 - sv[o]; sv[o + 1] = 2 * v2 - sv[o + 1]; const double ft = K[7]; return ft == 0 ? v2 : ft == 1 ? v1 * K[11] : x - K[11] * v1 - v2; }
  double dist (const double* K, double x, int c, double mix) { const int m = (int) K[4]; const double xx = x * K[1]; const double y0 = (dsShape (m, (p[c] + xx) * 0.5) + dsShape (m, xx)) * 0.5; p[c] = xx; const double y1 = y0 - dx[c] + 0.995 * dy[c]; dx[c] = y0; dy[c] = y1; lp[c] += (y1 - lp[c]) * K[3]; return x * (1 - mix) + lp[c] * K[2] * mix; }
  void tick (const double* K, double l, double r, double g) { const double am = K[0] * g;
    if (am > 0) { const double pf = K[6]; if (pf == 1) { l = flt (K, l, 0); r = flt (K, r, 1); }
      if (K[4] == 8) { if (++sc >= K[5]) { sc = 0; sh[0] = l; sh[1] = r; } l = l * (1 - am) + sh[0] * am; r = r * (1 - am) + sh[1] * am; } else { l = dist (K, l, 0, am); r = dist (K, r, 1, am); }
      if (pf == 2) { l = flt (K, l, 0); r = flt (K, r, 1); } }
    oL = l; oR = r; }
  void tickH (const double* K, double l, double r, double g) { const double hm = K[12] * g, dm = K[16] * g;
    if (hm > 0 || dm > 0) { const int M = 8191; if (hb0.empty()) { hb0.assign (8192, 0.f); hb1.assign (8192, 0.f); } float* b0 = hb0.data(); float* b1 = hb1.data(); const int w = hw; const double U = K[13], rate = K[14], det = K[15]; b0[w] = (float) l; b1[w] = (float) r; double wl = 0, wr = 0;
      for (int k = 0; k < U; k++) { ph[k] += rate * (1 + k * 0.137) / sr; if (ph[k] >= 1) { ph[k] -= 1; ht[k] = rr() * 2 - 1; } hr[k] += (ht[k] - hr[k]) * 0.0002;
        const double D = (0.006 + k * 0.0013 + det * 0.0045 * (0.5 + 0.5 * std::sin (TAU * ph[k]) + 0.3 * hr[k])) * sr, rp = w - D; const int ri = (int) std::floor (rp); const double fr = rp - ri; const float* b = (k & 1) ? b1 : b0;
        const double y = b[ri & M] + ((double) b[(ri + 1) & M] - b[ri & M]) * fr, pn = U > 1 ? k / (U - 1) * 2 - 1 : 0; wl += y * (1 - pn) * 0.5; wr += y * (1 + pn) * 0.5; }
      wl *= 2 / U; wr *= 2 / U; double L2 = l * (1 - hm) + wl * hm * 1.2, R2 = r * (1 - hm) + wr * hm * 1.2;
      if (dm > 0) { auto tp = [w] (const float* b, double D) { return (double) b[(int) std::floor (w - D) & 8191]; }; const double dl = (tp (b1, K[17]) - tp (b1, K[19])) * 0.5, drr = (tp (b0, K[18]) - tp (b0, K[20])) * 0.5; L2 += dl * dm; R2 += drr * dm; }
      l = L2; r = R2; hw = (w + 1) & M; }
    oL = l; oR = r; } };
}
