// ARPEGGIATOR: segundo sinte dedicado al arpegio — traducción directa de la web.
#pragma once
#include "GGlitch.h"
namespace mg {
static const double ARDIV[8] = { 1, 0.5, 0.25, 0.125, 1.0 / 3, 1.0 / 6, 0.75, 0.375 }; static const int ARV = 8, ARU = 7;
inline double arH (double seed, double a, double b) { return gg01 (seed * 7919 + a * 1013 + b * 65537 + 17); }
inline int melVary (int ni, double sd, double pos, int q) { const double r = arH (sd, pos, 60 + q); if (arH (sd, pos, 70 + q) < 0.12) return -1; return (int) clamp (ni + (r < 0.2 ? 0 : r < 0.38 ? -1 : r < 0.56 ? 1 : r < 0.68 ? 2 : r < 0.8 ? -2 : r < 0.9 ? 3 : -3), 0, 31); }
struct ArpVoice { int act = 0; double wait = 0, age = 0, gate = 0, rel = 0, n = 60, f = 0, vel = 0, env = 0; int st = 0; double fe = 0, cut = 1000, res = 0, pos = 0, pL = 0, pR = 0, dec = 1, dk = 0, ph[ARU] {}, rt[ARU] {}, s1 = 0, s2 = 0, gm = 1, gk = 0; };
struct Arp {
  static constexpr int VCBv[4] = { 0, 1, 2, 4 };
  double sr, base[NV] {}, L[NV * 4 + 4] {}, oL = 0, oR = 0; long long c = 0; long long last = -1; double flash[32] {}; int cur = -1; uint32_t nx = 99991; double rs = 0; ArpVoice v[ARV]; double glF = 0; int mRow = 0;
  int apS0[4], apV[4][16];
  explicit Arp (double s) : sr (s) { for (int r = 0; r < 4; r++) { apS0[r] = r ? IJ3 ("ap", r, "s0") : I::ap_s0; for (int p = 0; p < 16; p++) apV[r][p] = pidx (r ? "ap" + std::to_string (r) + "v" + std::to_string (p) : "ap_v" + std::to_string (p)); } }
  void clear() { for (auto& q : v) q.act = 0; }
  template <class PA, class SA> void hit (const PA& P, const SA& S, double seed, double pos, double len, bool* out) { const int rm = toI32 (P[I::ar_rmode]); const double dens = S[I::ar_dens], k = clamp (toI32 (P[I::ar_eu]), 1, len), rot = std::fmod (rs, len), pr = std::fmod (pos + rot, len);
    bool h = true; if (rm == 1) h = std::fmod (pr * k, len) < k; else if (rm == 2) h = arH (seed, pos, 1) < dens; else if (rm == 3) { const double kk = std::max (1.0, jround (dens * len)); h = std::fmod (pr * kk, len) < kk; if (arH (seed, pos, 9) < 0.22) h = ! h; if (std::fmod (pos, 4) == 0 && arH (seed, pos, 8) < 0.5) h = true; }
    out[0] = h; out[1] = arH (seed, pos, 2) < S[I::ar_ratp] * (rm == 3 ? 2 : 1); out[2] = arH (seed, pos, 3) < S[I::ar_tie]; out[3] = arH (seed, pos, 4) < S[I::ar_acc]; }
  template <class E, class PA> double note (E& e, const PA& P, double seed, long long cc, double pos) { int nb = 0; for (int q = 0; q < e.chordN; q++) { const double x = e.chord[q]; bool dup = false; for (int j = 0; j < nb; j++) if (base[j] == x) dup = true; if (! dup) base[nb++] = x; }
    if (! nb) return -1; const int pat = toI32 (P[I::ar_pat]); const bool asPlayed = pat == 11; if (! asPlayed) for (int q = 1; q < nb; q++) { const double x = base[q]; int j = q - 1; while (j >= 0 && base[j] > x) { base[j + 1] = base[j]; j--; } base[j + 1] = x; }
    const int oct = (int) clamp (toI32 (P[I::ar_oct]), 1, 4), om = toI32 (P[I::ar_omode]); int m = 0;
    if (om == 3) { for (int q = 0; q < nb; q++) L[m++] = base[q]; }
    else for (int o = 0; o < oct; o++) { const int oo = om == 1 ? -o : om == 2 ? o - (int) std::floor ((oct - 1) / 2.0) : o; for (int q = 0; q < nb; q++) L[m++] = base[q] + 12 * oo; }
    if (om == 1) for (int a = 0, b = m - 1; a < b; a++, b--) std::swap (L[a], L[b]);
    long long j = 0;
    if (pat == 0 || pat == 7 || pat == 11) j = cc % m; else if (pat == 1) j = m - 1 - cc % m;
    else if (pat == 2 || pat == 3) { const long long per = std::max (1, 2 * m - 2), q = cc % per, u = q < m ? q : 2 * m - 2 - q; j = pat == 2 ? u : m - 1 - u; }
    else if (pat == 4) j = (long long) std::floor (arH (seed, pos, 5) * m);
    else if (pat == 5) { const long long q = cc % m; j = q % 2 == 0 ? q >> 1 : m - 1 - (q >> 1); }
    else if (pat == 6) { const long long q = cc % m, mid = (m - 1) >> 1, s = (q + 1) >> 1; j = (long long) clamp ((double) (q % 2 ? mid + s : mid - s), 0, m - 1); }
    else if (pat == 8 || pat == 9) { if (m < 2) j = 0; else { const long long q = cc % (2 * (m - 1)); j = q % 2 == 0 ? (pat == 8 ? m - 1 : 0) : (pat == 8 ? (q >> 1) % (m - 1) : 1 + (q >> 1) % (m - 1)); } }
    else { static const int DD[4] = { -2, -1, 1, 2 }; long long w = (long long) std::floor (arH (seed, 0, 6) * m); for (long long q = 1; q <= cc; q++) { w += DD[(int) std::floor (arH (seed, (double) q, 6) * 4)]; while (w < 0 || w >= m) w = w < 0 ? -w : 2 * (m - 1) - w; if (m == 1) w = 0; } j = w; }
    double n = L[(int) clamp ((double) j, 0, m - 1)]; if (om == 3) n += 12 * std::floor (arH (seed, pos, 7) * oct); return n; }
  template <class E> void block (E& e, int N) { const auto& P = e.P; const auto& S = e.S; for (int q = 0; q < 32; q++) flash[q] *= 0.9;
    if (P[I::ar_on] < 1 || e.chordN < 1) return;
    const double step = ARDIV[(int) clamp (toI32 (P[I::ar_div]), 0, 7)], dB = N * e.bpm / 60 / sr, b0 = e.beat, sw = S[I::ar_swing]; const int len = (int) clamp (toI32 (P[I::ar_len]), 2, 32); const int evo = toI32 (P[I::ar_evo]);
    const double seed0 = toI32 (P[I::ar_seed]) + (evo > 0 ? std::floor (b0 / (4 * evo)) * 7919 : 0), stepS = step * 60 / e.bpm * sr, vr = S[I::ar_var], kp = S[I::ar_keep]; const int vc = toI32 (P[I::ar_vcyc]);
    for (long long idx = (long long) std::floor (b0 / step) - 1; idx * step < b0 + dB; idx++) { const double tb = idx * step + ((idx & 1) ? sw * step * 0.5 : 0); if (tb < b0 || tb >= b0 + dB || idx == last) continue; last = idx;
      const int o = (int) clamp (jround ((tb - b0) / dB * N), 0, N - 1); const long long pos = ((idx % len) + len) % len; if (pos == 0) c = 0; cur = (int) pos; rs = seed0;
      double seed = seed0; if (vr > 0) { const double cyc = vc == 0 ? std::floor ((double) idx / len) : std::floor (idx * step / (4 * VCBv[vc])); if (arH (seed0, (double) pos, 40) >= kp && arH (seed0 + cyc * 131, (double) pos, 41) < vr) seed = seed0 + (std::fmod (cyc, 9973) + 1) * 104729; }
      if (toI32 (P[I::ar_pat]) == 12) { melody (e, idx, o, stepS); continue; }
      bool hr[4]; hit (P, S, seed, (double) pos, len, hr); if (! hr[0]) continue; flash[pos] = 1; const bool rat = hr[1], tie = hr[2], acc = hr[3];
      const bool chord = toI32 (P[I::ar_pat]) == 7; const int k = rat ? 2 + (int) std::floor (arH (seed, (double) pos, 12) * 3) : 1;
      for (int r = 0; r < k; r++) { const int oo = o + (int) jround (r * stepS / k); const double g = tie ? stepS * 1.02 : stepS / k * S[I::ar_gate] * (1 + S[I::ar_rgate] * (arH (seed, (double) pos, 18) - 0.5) * 1.6);
        if (chord) { for (int q = 0; q < e.chordN; q++) start (e, e.chord[q] + 12 * (double) (c % (int) clamp (toI32 (P[I::ar_oct]), 1, 4)), oo, g, acc, seed, (double) (pos * 16 + q)); }
        else { const double n = note (e, P, seed, c, (double) pos); if (n >= 0) start (e, n + (arH (seed, (double) pos, 19) < S[I::ar_roct] ? 12 : 0), oo, g, acc, seed, (double) pos); } }
      c++; } }
  template <class E> double mNote (E& e, long long i) { if (e.chordN < 1) return -1; double lo = 1e9; for (int q = 0; q < e.chordN; q++) if (e.chord[q] < lo) lo = e.chord[q]; int nb = 0;
    for (int q = 0; q < e.chordN; q++) { const double x = lo + std::fmod (std::fmod (e.chord[q] - lo, 12) + 12, 12); bool dup = false; for (int j = 0; j < nb; j++) if (base[j] == x) dup = true; if (! dup) base[nb++] = x; }
    for (int q = 1; q < nb; q++) { const double x = base[q]; int j = q - 1; while (j >= 0 && base[j] > x) { base[j + 1] = base[j]; j--; } base[j + 1] = x; } return base[i % nb] + 12 * std::floor ((double) i / nb); }
  template <class E> void melody (E& e, long long idx, int o, double stepS) { const auto& P = e.P; const auto& S = e.S; const int Ln = (int) clamp (toI32 (P[I::ap_len]), 1, 16); const long long pos = ((idx % Ln) + Ln) % Ln; const int kp = (int) clamp (toI32 (P[I::ap_keep]), 0, 16), nr = (int) clamp (toI32 (P[I::ap_rows]), 1, 4);
    const long long fl = (long long) std::floor ((double) idx / Ln); const int row = (int) (((fl % nr) + nr) % nr); static const int HI[4] = { 0, 1, 2, 4 }; const int b = apS0[row] + (int) pos * 5, hits = HI[(int) clamp (toI32 (P[b]), 0, 3)]; cur = (int) pos; mRow = row; if (! hits) return; flash[pos] = 1;
    static const int VC[6] = { 1, 2, 3, 4, 6, 8 }, VM[6] = { 0, 2, 3, 4, 6, 8 }; const long long cyc = (long long) std::floor ((double) fl / VC[(int) clamp (toI32 (P[I::ap_vcyc]), 0, 5)]); const int mem = VM[(int) clamp (toI32 (P[I::ap_vmem]), 0, 5)]; const long long cv = mem ? ((cyc % mem) + mem) % mem : cyc;
    const bool vary = (pos >= kp || P[apV[row][pos]] >= 1) && ! (mem && cv == 0); const double sd = toI32 (P[I::ap_vseed]) * 7919.0 + (double) cv * 104729 + row * 31;
    const double pj = S[I::ap_pj], po1 = S[I::ap_po1], po2 = S[I::ap_po2], prt = S[I::ap_prat], pgr = S[I::ap_pgr]; const bool rnd = pj > 0 || po1 > 0 || po2 > 0 || prt > 0 || pgr > 0; const double sr2 = toI32 (P[I::ap_vseed]) * 131.0 + (double) fl * 7919 + row * 17; const int as = toI32 (P[I::ar_seed]);
    for (int q = 0; q < hits; q++) { int ni = toI32 (P[b + 1 + q]); if (ni < 0) continue;
      if (vary) { ni = melVary (ni, sd, (double) pos, q); if (ni < 0) continue; }
      const double sub = stepS / hits; const int o2 = o + (int) jround (q * sub); const bool acc = pos == 0 && q == 0; const double hh = (double) (pos * 4 + q);
      if (! rnd) { const double n = mNote (e, ni); if (n < 0) continue; start (e, n, o2, sub * S[I::ar_gate], acc, as, hh); continue; }
      if (pj > 0 && arH (sr2, hh, 81) < pj) { const double r = arH (sr2, hh, 82); ni = std::max (0, ni + (r < 0.3 ? -1 : r < 0.6 ? 1 : r < 0.8 ? -2 : 2)); }
      const double n0 = mNote (e, ni); if (n0 < 0) continue; const double oc = po2 > 0 && arH (sr2, hh, 83) < po2 ? 24 : po1 > 0 && arH (sr2, hh, 84) < po1 ? 12 : 0, n = n0 + oc;
      if (pgr > 0 && arH (sr2, hh, 85) < pgr) { const double gn = mNote (e, std::max (0, ni + (arH (sr2, hh, 86) < 0.5 ? -1 : 1))) + oc, d = jround (sub * 0.25);
        if (gn >= 0) start (e, gn, o2, std::max (8.0, d * 0.9), false, as, hh); start (e, n, o2 + (int) d, (sub - d) * S[I::ar_gate], acc, as, hh); continue; }
      const int k = prt > 0 && arH (sr2, hh, 87) < prt ? 2 + (int) std::floor (arH (sr2, hh, 88) * 2) : 1;
      for (int j = 0; j < k; j++) start (e, n, o2 + (int) jround (j * sub / k), sub / k * S[I::ar_gate], acc && j == 0, as, hh); }
    c++; }
  template <class E> void start (E& e, double n, int o, double gate, bool acc, double seed, double pos) { if (e.P[I::gg_fol] >= 1 && e.P[I::gg_on] >= 1) { auto& G = e.gg; G.fN = n; G.fire (e, o, acc ? 1.8 : 1, -1); G.fN = -1; } start2 (e, n, o, gate, acc, seed, pos); }
  template <class E> void start2 (E& e, double n, int o, double gate, bool acc, double seed, double pos) { const auto& P = e.P; const auto& S = e.S; ArpVoice* vp = nullptr; double old = -1; for (auto& q : v) { if (! q.act) { vp = &q; break; } if (q.age > old) { old = q.age; vp = &q; } } ArpVoice& vv = *vp;
    auto r = [&] (int k) { return arH (seed, pos, 10 + k) - 0.5; }; const double kt = (n - 60) / 12; const int U = (int) clamp (toI32 (P[I::ar_uni]), 1, ARU);
    vv.act = 1; vv.wait = o; vv.age = 0; vv.gate = std::max (8.0, jround (gate)); vv.rel = 0; vv.n = n; vv.st = 0; vv.env = 0; vv.fe = 1; vv.s1 = 0; vv.s2 = 0;
    vv.vel = (acc ? 1 : 0.72) * (1 - S[I::ar_rvel] * (r (5) + 0.5) * 0.6);
    const double cents = S[I::ar_rdet] * r (3) * 2 + S[I::ar_kdet] * std::max (0.0, kt) * 30; vv.f = mtof (n + cents / 100 + 12 * toI32 (P[I::ar_ooct]));
    vv.gm = 1; vv.gk = 0; { const double gt = S[I::ar_glide]; if (gt > 0.5 && glF > 0 && arH (seed, pos, 23) < S[I::ar_glp]) { vv.gm = glF / vv.f; vv.gk = std::exp (-4 / (gt * 0.001 * sr)); } glF = vv.f; }
    vv.cut = S[I::ar_cut] * std::pow (2.0, S[I::ar_kcut] * kt * 1.5 + S[I::ar_rcut] * r (1) * 4); vv.res = clamp (S[I::ar_res] + S[I::ar_kres] * kt * 0.25 + S[I::ar_rres] * r (2) * 1.2, 0, 0.97);
    const double pan = clamp ((S[I::ar_kpan] * kt * 0.6 + S[I::ar_rpan] * r (4) * 2) * S[I::ar_width], -1, 1), x = (pan + 1) * PI / 4; vv.pL = std::cos (x) * std::sqrt (2.0); vv.pR = std::sin (x) * std::sqrt (2.0);
    vv.dec = std::pow (2.0, -S[I::ar_kdec] * kt + S[I::ar_rdec] * r (6) * 2); vv.dk = 1 - std::exp (-1 / (std::max (0.005, S[I::ar_dec] / 1000 * vv.dec) * sr)); vv.pos = clamp (S[I::ar_pos] + S[I::ar_rpos] * r (7) * 2, 0, 1);
    const double ud = S[I::ar_udet] * (1 + S[I::ar_kdet] * std::max (0.0, kt)); for (int u = 0; u < U; u++) { vv.rt[u] = std::pow (2.0, (U > 1 ? (double) u / (U - 1) * 2 - 1 : 0) * ud / 1200); vv.ph[u] = U > 1 ? gg01 (n * 31 + u * 7 + pos) : 0; } }
  template <class E> void step (E& e) { const auto& P = e.P; const auto& S = e.S; double oL_ = 0, oR_ = 0; int any = 0; for (auto& q : v) if (q.act) { any = 1; break; } if (! any) { oL = 0; oR = 0; return; }
    const int src = toI32 (P[I::ar_src]), slot = src == 0 ? 2 : src == 1 ? 0 : 1, U = (int) clamp (toI32 (P[I::ar_uni]), 1, ARU), ft = toI32 (P[I::ar_ftype]); const double un = 1 / std::sqrt ((double) U), fenv = S[I::ar_fenv], drv = S[I::ar_drive], lvl = S[I::ar_lvl] * 0.14;
    const double ca = 1 / std::max (1.0, S[I::ar_atk] / 1000 * sr), sus = S[I::ar_sus], cr = 1 - std::exp (-1 / (std::max (0.005, S[I::ar_rel] / 1000) * sr)), fdk = std::exp (-1 / (std::max (0.005, S[I::ar_fdec] / 1000) * sr)); const auto& tb = e.tc[slot]; const int nf = e.tnf[slot];
    for (auto& vv : v) { if (! vv.act) continue; if (vv.wait > 0) { vv.wait--; continue; }
      if (vv.st == 0) { vv.env += ca; if (vv.env >= 1) { vv.env = 1; vv.st = 1; } } else if (vv.st == 1) { vv.env += (sus - vv.env) * vv.dk; } else { vv.env -= vv.env * cr; if (vv.env < 1e-4) { vv.act = 0; continue; } }
      if (vv.st < 2 && vv.age >= vv.gate) vv.st = 2;
      double s = 0; if (vv.gk > 0) { vv.gm = 1 + (vv.gm - 1) * vv.gk; if (std::abs (vv.gm - 1) < 1e-5) { vv.gm = 1; vv.gk = 0; } } const double vf = vv.f * vv.gm;
      if (src <= 2) { const double fp = vv.pos * (nf - 1); const int fi0 = std::max (0, std::min (nf - 2, toI32 (fp))); const double ff = nf > 1 ? fp - fi0 : 0; const int mp = e.mipFor (vf * vv.rt[U - 1]), o0 = (fi0 * NM + mp) * TN, o1 = ((nf > 1 ? fi0 + 1 : fi0) * NM + mp) * TN;
        for (int u = 0; u < U; u++) { double p = vv.ph[u] + vf * vv.rt[u] / sr; p -= std::floor (p); vv.ph[u] = p; s += e.rdT (tb, o0, o1, ff, p); } }
      else if (src == 7) { uint32_t x = nx; x ^= x << 13; x ^= x >> 17; x ^= x << 5; nx = x; s = (nx / 4294967296.0 * 2 - 1) * 1.5; }
      else { const int w = src == 3 ? 0 : src == 4 ? 1 : src == 5 ? 3 : 2; for (int u = 0; u < U; u++) { const double inc = vf * vv.rt[u] / sr; s += ggOsc (w, vv.ph[u], std::min (0.5, inc)); double p = vv.ph[u] + inc; p -= std::floor (p); vv.ph[u] = p; } }
      s *= un;
      const double fc = clamp (vv.cut * std::pow (2.0, fenv * vv.fe * vv.vel), 20, sr * 0.45), g = std::tan (PI * fc / sr), k = 2 - 2 * vv.res, a1 = 1 / (1 + g * (g + k)), a2 = g * a1, a3 = g * a2;
      const double v3 = s - vv.s2, v1 = a1 * vv.s1 + a2 * v3, v2 = vv.s2 + a2 * vv.s1 + a3 * v3; vv.s1 = 2 * v1 - vv.s1; vv.s2 = 2 * v2 - vv.s2;
      double y = ft == 0 ? v2 : ft == 1 ? v1 * k : s - k * v1 - v2; if (drv > 0) y = std::tanh (y * (1 + drv * 5)) / (1 + drv);
      y *= vv.env * vv.vel * lvl; oL_ += y * vv.pL; oR_ += y * vv.pR; vv.fe *= fdk; vv.age++; }
    oL = oL_; oR = oR_; }
};
} // namespace mg
