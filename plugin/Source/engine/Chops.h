// CHOPS: vocal chops generativos sobre un sample — traducción directa de la web.
#pragma once
#include "Arp.h"
namespace mg {
inline double chH (double seed, double pos, double salt) { return gg01 (seed * 1000003 + pos * 7919 + salt * 104729); }
static const double CHDIV[6] = { 1, 0.5, 1.0 / 3, 0.25, 1.0 / 6, 0.125 }; static const int CHV = 8, CHON = 128, CHT = 2 + CHV * 2; static const int CHPENT[5] = { 0, 3, 5, 7, 10 };
struct ChVoice { int act = 0; double wait = 0, pos = 0, inc = 1, st = 0, en = 0, len = 0, age = 0, att = 1, rel = 1, amp = 0, gL = 0, gR = 0, a1 = 0, a2 = 0, a3 = 0, z[4] {}; };
struct Chops {
  double sr, rs = 0; std::vector<float> Ls, Rs; const float* L = nullptr; const float* R = nullptr; int n = 0; int on[CHON] {}; int non = 0, cur = -1; double oL = 0, oR = 0, base[NV] {}, pg[2] {}; int pre = 1; ChVoice v[CHV];
  explicit Chops (double s) : sr (s) {}
  bool any() const { for (auto& q : v) if (q.act) return true; return false; }
  void setSample (std::vector<float> l, std::vector<float> r, int nn) { Ls = std::move (l); Rs = std::move (r); L = Ls.empty() ? nullptr : Ls.data(); R = Rs.empty() ? L : Rs.data(); n = L ? nn : 0; for (auto& q : v) q.act = 0; non = 0; if (! L || n < 1024) return;
    const int hop = 512, nb = n / hop; std::vector<double> e ((size_t) nb), fl ((size_t) nb, 0.0);
    for (int j = 0; j < nb; j++) { double s = 0; for (int i = j * hop; i < j * hop + hop; i++) s += (double) L[i] * L[i] + (double) R[i] * R[i]; e[(size_t) j] = s; }
    double mu = 0; for (int j = 1; j < nb; j++) { fl[(size_t) j] = std::max (0.0, e[(size_t) j] - e[(size_t) j - 1]); mu += fl[(size_t) j]; } mu /= std::max (1, nb - 1);
    double sd = 0; for (int j = 1; j < nb; j++) sd += (fl[(size_t) j] - mu) * (fl[(size_t) j] - mu); sd = std::sqrt (sd / std::max (1, nb - 1)); const double th = mu + 1.2 * sd;
    int last = 0; on[non++] = 0; for (int j = 1; j < nb - 1 && non < CHON; j++) if (fl[(size_t) j] > th && fl[(size_t) j] >= fl[(size_t) j - 1] && fl[(size_t) j] >= fl[(size_t) j + 1] && j * hop - last > hop * 4) { on[non++] = j * hop; last = j * hop; } }
  template <class PA, class SA> bool hit (const PA& P, const SA& S, double seed, double pos, double len) { const int rm = toI32 (P[I::ch_rmode]); const double dens = S[I::ch_dens]; if (rm == 0) return chH (seed, pos, 1) < 0.25 + 0.75 * dens;
    if (rm == 1) { const double k = clamp (toI32 (P[I::ch_eu]), 1, len), pr = std::fmod (pos + std::fmod (rs, len), len); return std::fmod (pr * k, len) < k; }
    if (rm == 2) { const double w = std::fmod (pos, 4) == 0 ? 0.8 : std::fmod (pos, 2) == 0 ? 0.35 : 0.55; return chH (seed, pos, 1) < w * dens * 1.4; } return chH (seed, pos, 1) < dens; }
  template <class E> void block (E& e, int N) { const auto& P = e.P; const auto& S = e.S; if (! n || P[I::ch_on] < 1) { cur = -1; return; }
    const double step = CHDIV[(int) clamp (toI32 (P[I::ch_div]), 0, 5)], dB = N * e.bpm / 60 / sr, b0 = e.beat, sw = S[I::ch_swing]; const int len = (int) clamp (toI32 (P[I::ch_len]), 2, 32), evo = toI32 (P[I::ch_evo]); const double stepS = step * 60 / e.bpm * sr, vr = S[I::ch_var], kp = S[I::ch_keep]; const int vc = toI32 (P[I::ch_vcyc]);
    if (P[I::ch_seq] >= 1) { const int sl = (int) clamp (toI32 (P[I::ch_slen]), 1, 64), ss = toI32 (P[I::ch_sseed]); const bool fill = P[I::ch_fill] >= 1; const int B = I::cq0;
      for (long long idx = (long long) std::floor (b0 / step) - 2; (idx - 1) * step < b0 + dB; idx++) { const long long cyc = (long long) std::floor ((double) idx / sl), pos = ((idx % sl) + sl) % sl; const int q = B + (int) pos * 7;
        const double tb = idx * step + ((idx & 1) ? sw * step * 0.5 : 0) + toI32 (P[q + 3]) / 100.0 * step; if (tb < b0 || tb >= b0 + dB) continue;
        int val = toI32 (P[q]); if (P[q + 6] >= 1) { const double r = chH (ss + (double) cyc * 131, (double) pos, 47); val = r < 0.45 ? 0 : r < 0.68 ? 1 : r < 0.8 ? 2 : r < 0.9 ? 3 : r < 0.97 ? 4 : 5; } cur = (int) pos; if (! val) continue;
        const int c = toI32 (P[q + 2]); bool ok = true; if (c >= 1 && c <= 9) { const int* AB = GQAB[c - 1]; ok = ((cyc % AB[1]) + AB[1]) % AB[1] == AB[0] - 1; } else if (c == 10) ok = fill; else if (c == 11) ok = ! fill; else if (c == 12) ok = pre != 0; else if (c == 13) ok = ! pre; else if (c == 14) ok = cyc == 0; else if (c == 15) ok = cyc != 0;
        const int pr = toI32 (P[q + 1]); if (ok && pr < 100) ok = chH (ss, (double) idx, 48) * 100 < pr; if ((c >= 1 && c <= 11) || pr < 100) pre = ok ? 1 : 0; if (! ok) continue;
        const double seed = toI32 (P[I::ch_seed]) + (evo > 0 ? std::floor (idx * step / (4 * evo)) * 7919 : 0); rs = seed;
        fire (e, (int) clamp (jround ((tb - b0) / dB * N), 0, N - 1), seed, (double) pos, stepS, val, toI32 (P[q + 4]), toI32 (P[q + 5])); } return; }
    for (long long idx = (long long) std::floor (b0 / step) - 1; idx * step < b0 + dB; idx++) { const double tb = idx * step + ((idx & 1) ? sw * step * 0.5 : 0); if (tb < b0 || tb >= b0 + dB) continue;
      const int o = (int) clamp (jround ((tb - b0) / dB * N), 0, N - 1); const long long pos = ((idx % len) + len) % len; const double seed0 = toI32 (P[I::ch_seed]) + (evo > 0 ? std::floor (idx * step / (4 * evo)) * 7919 : 0); cur = (int) pos; rs = seed0;
      double seed = seed0; if (vr > 0) { const double cyc = vc == 0 ? std::floor ((double) idx / len) : std::floor (idx * step / (4 * Arp::VCBv[vc])); if (chH (seed0, (double) pos, 40) >= kp && chH (seed0 + cyc * 131, (double) pos, 41) < vr) seed = seed0 + (std::fmod (cyc, 9973) + 1) * 104729; }
      if (hit (P, S, seed, (double) pos, len)) fire (e, o, seed, (double) pos, stepS); } }
  template <class E> void fire (E& e, int o, double seed, double pos, double stepS, int sv = 0, int sp = 0, int slc = 0) { const auto& P = e.P; const auto& S = e.S; const int ns = (int) clamp (toI32 (P[I::ch_slices]), 2, 64);
    double a = std::floor (clamp (S[I::ch_reg0], 0, 0.99) * n), b = std::floor (clamp (std::max (S[I::ch_reg1], S[I::ch_reg0] + 0.01), 0, 1) * n); if (b - a < 256) b = std::min ((double) n, a + 256);
    const int pk = toI32 (P[I::ch_pick]); double si;
    if (pk == 0) si = std::floor (chH (seed, pos, 3) * ns); else if (pk == 1) si = std::fmod (pos, ns); else if (pk == 2) si = ns - 1 - std::fmod (pos, ns); else if (pk == 3) { const double m = 2 * ns - 2, t = std::fmod (pos, m); si = t < ns ? t : m - t; } else si = std::floor (chH (seed, 0, 3) * ns); if (slc > 0) si = (slc - 1) % ns;
    const int sm = toI32 (P[I::ch_smode]); double st = a + std::floor (si * (b - a) / ns), en = a + std::floor ((si + 1) * (b - a) / ns);
    if (sm == 1) { const double sl = std::floor ((b - a) / ns); st = a + std::floor (chH (seed, pos, 4) * (b - a - sl)); en = st + sl; }
    else if (sm == 2) { int c = 0, f = -1; for (int q = 0; q < non; q++) if (on[q] >= a && on[q] < b) { if (f < 0) f = q; c++; } if (c > 0) { const int k = (int) std::fmod (si, c); st = on[f + k]; en = k + 1 < c ? on[f + k + 1] : b; } }
    double semi = toI32 (P[I::ch_trans]) + sp; const int pm = toI32 (P[I::ch_pmode]), root = toI32 (P[I::ch_root]);
    if (pm == 1 && e.chordN > 0) semi += e.chord[(int) std::floor (chH (seed, pos, 5) * e.chordN)] - root;
    else if (pm == 2 && e.chordN > 0) { int m = 0; for (int q = 0; q < e.chordN; q++) { const double x = e.chord[q]; int j = m - 1; while (j >= 0 && base[j] > x) { base[j + 1] = base[j]; j--; } base[j + 1] = x; m++; } semi += base[(int) std::fmod (pos, m)] - root; }
    else if (pm == 3) semi += CHPENT[(int) std::floor (chH (seed, pos, 5) * 5)];
    else if (pm == 4 && e.chordN > 0) { double lo = 1e9; for (int q = 0; q < e.chordN; q++) lo = std::min (lo, (double) e.chord[q]); double d = std::fmod (std::fmod (jround (lo) - root, 12) + 12, 12); if (d > 6) d -= 12; semi += d; }
    const int oc = toI32 (P[I::ch_oct]); if (oc > 0) semi += 12 * (std::floor (chH (seed, pos, 6) * (2 * oc + 1)) - oc);
    const double rate = std::pow (2.0, semi / 12); const bool rev = chH (seed, pos, 7) < S[I::ch_rev]; const int rm = toI32 (P[I::ch_rmode]); const bool stut = chH (seed, pos, 8) < S[I::ch_stut] * (rm == 4 ? 2 : 1);
    const int k = sv > 0 ? (sv >= 3 ? sv - 1 : 1) : stut ? 2 + (int) std::floor (chH (seed, pos, 9) * (rm == 4 ? 5 : 3)) : 1; const bool acc = sv > 0 ? sv == 2 : chH (seed, pos, 10) < S[I::ch_acc]; const double pan = clamp ((chH (seed, pos, 11) - 0.5) * 2 * S[I::ch_spread], -1, 1);
    const double fc = clamp (S[I::ch_cut] * std::pow (2.0, (chH (seed, pos, 12) - 0.5) * 6 * S[I::ch_rcut]), 40, std::min (18000.0, sr * 0.45)), g = std::tan (PI * fc / sr), kq = 2 - 1.9 * S[I::ch_res], a1 = 1 / (1 + g * (g + kq));
    const double dur = stepS * S[I::ch_gate] / k, att = std::max (1.0, jround (S[I::ch_atk] / 1000 * sr)), rel = std::max (1.0, jround (S[I::ch_rel] / 1000 * sr)); ggPan (pan, pg, 0);
    for (int j = 0; j < k; j++) { ChVoice* vp = nullptr; double oldest = -1; for (auto& q : v) { if (! q.act) { vp = &q; break; } if (q.age > oldest) { oldest = q.age; vp = &q; } } ChVoice& vv = *vp;
      vv.act = 1; vv.wait = o + jround (j * stepS / k); vv.st = st; vv.en = std::max (st + 2, en); vv.pos = rev ? vv.en - 2 : st; vv.inc = rev ? -rate : rate; vv.len = std::max (2.0, std::min (jround (dur), std::floor ((vv.en - vv.st - 2) / rate))); vv.age = 0;
      const double h = (double) (toI32 (vv.len) >> 1); vv.att = std::max (1.0, std::min (att, h)); vv.rel = std::max (1.0, std::min (rel, h)); vv.amp = (acc ? 1 : 0.72) * 1.41421356; vv.gL = pg[0]; vv.gR = pg[1]; vv.a1 = a1; vv.a2 = g * a1; vv.a3 = g * g * a1; for (auto& z : vv.z) z = 0; } }
  void step() { double Lo = 0, Ro = 0; for (int i = 0; i < CHV; i++) { ChVoice& vv = v[i]; if (! vv.act) continue; if (vv.wait > 0) { vv.wait--; continue; }
      const double p0 = std::floor (vv.pos), f = vv.pos - p0; if (p0 < vv.st || p0 + 1 >= vv.en || vv.age >= vv.len) { vv.act = 0; continue; } const size_t i0 = (size_t) p0;
      double xl = L[i0] + ((double) L[i0 + 1] - L[i0]) * f, xr = R[i0] + ((double) R[i0 + 1] - R[i0]) * f; double* z = vv.z;
      { const double v3 = xl - z[1], v1 = vv.a1 * z[0] + vv.a2 * v3, v2 = z[1] + vv.a2 * z[0] + vv.a3 * v3; z[0] = 2 * v1 - z[0]; z[1] = 2 * v2 - z[1]; xl = v2; }
      { const double v3 = xr - z[3], v1 = vv.a1 * z[2] + vv.a2 * v3, v2 = z[3] + vv.a2 * z[2] + vv.a3 * v3; z[2] = 2 * v1 - z[2]; z[3] = 2 * v2 - z[3]; xr = v2; }
      const double g = std::min (1.0, (vv.age + 1) / vv.att) * std::min (1.0, (vv.len - vv.age) / vv.rel) * vv.amp; Lo += xl * vv.gL * g; Ro += xr * vv.gR * g; vv.pos += vv.inc; vv.age++; }
    oL = Lo; oR = Ro; }
  int tele (float* o, int k) { o[k++] = (float) cur; o[k++] = (float) n; for (int i = 0; i < CHV; i++) { const auto& vv = v[i]; o[k++] = (float) (vv.act && vv.wait <= 0 && n ? vv.pos / n : -1); o[k++] = (float) (vv.act ? 1 - vv.age / std::max (1.0, vv.len) : 0); } return k; }
};
} // namespace mg
