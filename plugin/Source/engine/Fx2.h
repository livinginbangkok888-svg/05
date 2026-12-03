// Espectral B/C, delays/pitch delays/reverbs extra (envíos) y coeficientes del EQ Eight — traducción directa de la web.
#pragma once
#include "Fx1.h"
#include <memory>
namespace mg {
struct SpecSlot { double sr; int j; float B0[NB] {}, A1[NB] {}, A2[NB] {}; double Q = -1; float X1[128] {}, X2[128] {}, Y1[128] {}, Y2[128] {}, Gt[128], Gs[128] {}, Gd[128] {}; double A = 0, T = 0, Sw = 0; int on = 0; double onA = 0.004; int m = 0, n = 0, act = 0; double mix = 0, gain = 1, K1 = 0.4, wL = 0, wR = 0, im = 1; int iSel;
  SpecSlot (double s, int jj) : sr (s), j (jj) { for (auto& g : Gt) g = 1; iSel = pidx (j == 1 ? "rt_sp_b" : "rt_sp_c"); }
  void clear() { for (int b = 0; b < 128; b++) { X1[b] = X2[b] = Y1[b] = Y2[b] = 0; } A = 0; }
  template <class E> void block (E& e, int N) { const auto& P = e.P; const auto& S = e.S; const int* X = TB().SPX[j]; const double dt = N / sr; const int mm = toI32 (P[iSel]) & 255; on = P[X[0]] >= 1 ? 1 : 0;
    int nn = 0; for (int b = 0; b < 8; b++) nn += (mm >> b) & 1; m = mm; n = nn; act = nn > 0 && (on || A > 0.0005) ? 1 : 0; if (! act) return;
    if (on) { T += dt; Sw += S[X[6]] * dt; const double base = pingpong (S[X[5]] + Sw + S[X[7]] * std::sin (TAU * S[X[8]] * T)), p1 = pingpong (base + S[X[10]]);
      const int sd = toI32 (P[X[9]]), smd = toI32 (P[X[11]]); const bool inv = P[X[13]] >= 1; const double flo = S[X[14]], th = S[X[12]]; const auto& mb = e.mapB;
      for (int c = 0; c < 2; c++) { const int p = (int) std::min (255.0, jround ((c ? p1 : base) * 255)); for (int b = 0; b < NB; b++) { const int qq = (int) std::min (255.0, jround (b / 63.0 * 255)), x = sd ? p : qq, y = sd ? qq : p; double g = mb[y * MAPN + x] / 255.0; if (smd == 1 || smd == 2) g = g > th ? 1 : 0; if (inv) g = 1 - g; Gt[c * NB + b] = (float) (flo + (1 - flo) * g); } } }
    const int smd = toI32 (P[X[11]]); const double Qn = std::max (0.7, S[X[4]]); if (Qn != Q) { Q = Qn; for (int b = 0; b < NB; b++) { const double f = std::min (sr * 0.45, 20 * std::pow (1000.0, b / 63.0)), w0 = TAU * f / sr, al = std::sin (w0) / (2 * Qn), a0 = 1 + al; B0[b] = (float) (al / a0); A1[b] = (float) (-2 * std::cos (w0) / a0); A2[b] = (float) ((1 - al) / a0); } }
    K1 = 0.4 + S[X[15]]; mix = S[X[1]]; gain = S[X[2]]; onA = on ? 0.0015 : 0.004; const double gl = 1 - std::exp (-dt / (smd == 2 ? 0.012 : std::max (0.005, S[X[3]]))); for (int b = 0; b < 128; b++) Gd[b] = (float) (((double) Gt[b] - Gs[b]) * gl / N); }
  bool run (double xL, double xR) { A += (on - A) * onA; bool r = false;
    if (A > 0.0005) { const double am = A * mix, sh = 1.0 / n;
      for (int c = 0; c < 2; c++) { const double xin = c ? xR : xL; const int o = c * NB; double sum = 0;
        for (int b = 0; b < NB; b++) { const double y = (double) B0[b] * (xin - X2[o + b]) - (double) A1[b] * Y1[o + b] - (double) A2[b] * Y2[o + b]; X2[o + b] = X1[o + b]; X1[o + b] = (float) xin; Y2[o + b] = Y1[o + b]; Y1[o + b] = (float) y; sum += y * Gs[o + b]; }
        const double w = std::tanh (sum * gain * K1) * am * sh; if (c) wR = w; else wL = w; }
      im = 1 - am; r = true; }
    for (int b = 0; b < 128; b++) Gs[b] = (float) ((double) Gs[b] + Gd[b]); return r; } };
struct DlyU { double sr; std::vector<float> bL, bR; int w = 0; double cur = -1, tg = 0, lpL = 0, lpR = 0, hpL = 0, hpR = 0, g = 0, T = 0, fb = 0, tc = 0, pp = 0; std::unique_ptr<PShift> ps; int psOn = 0, psCas = 1; double oL = 0, oR = 0; int idle = 1;
  explicit DlyU (double s) : sr (s) {}
  bool set (bool on, double div, double fbv, double tone, double ppv, double stepBase, double pit, int pm, double sm, double gs = 1) { T = on ? 1 : 0; if (on && bL.empty()) { bL.assign (DLN, 0.f); bR.assign (DLN, 0.f); }
    tg = std::min ((double) DLN - 2048, DLYDIV[(int) clamp (toI32 (div), 0, 16)] * stepBase); if (cur < 0) cur = tg; fb = clamp (fbv, 0, 1.08); pp = ppv; tc = 1 - std::exp (-TAU * std::min (12000.0, tone) / sr);
    psOn = pit != 0 || sm > 0 ? 1 : 0; psCas = pm == 0 ? 1 : 0; if (psOn) { if (! ps) ps.reset (new PShift()); ps->setup (pit, sm, sr, gs); }
    const bool act = T == 1 || g > 1e-4; if (act && idle) { if (! bL.empty()) { std::fill (bL.begin(), bL.end(), 0.f); std::fill (bR.begin(), bR.end(), 0.f); } lpL = lpR = hpL = hpR = 0; cur = tg; } idle = act ? 0 : 1; return act; }
  void step (double inL, double inR) { cur += (tg - cur) * 0.00004; g += (T - g) * 0.004;
    const double rp = w - cur + DLN; const int ri = toI32 (rp); const double rf = rp - ri; double dl = bL[(size_t) (ri & DLM)] + ((double) bL[(size_t) ((ri + 1) & DLM)] - bL[(size_t) (ri & DLM)]) * rf, dr = bR[(size_t) (ri & DLM)] + ((double) bR[(size_t) ((ri + 1) & DLM)] - bR[(size_t) (ri & DLM)]) * rf;
    lpL += tc * (dl - lpL); lpR += tc * (dr - lpR); hpL += 0.012 * (lpL - hpL); hpR += 0.012 * (lpR - hpR); dl = lpL - hpL; dr = lpR - hpR;
    double fL = dl, fR = dr; if (psOn) { ps->run (dl, dr); dl = ps->oL; dr = ps->oR; if (psCas) { fL = dl; fR = dr; } }
    const double mi = (inL + inR) * 0.5; bL[(size_t) w] = (float) ((inL * (1 - pp) + mi * pp + std::tanh (fR * fb)) * T); bR[(size_t) w] = (float) ((inR * (1 - pp) + std::tanh (fL * fb)) * T); w = (w + 1) & DLM;
    oL = dl * g; oR = dr * g; } };
static const int VUL[8] = { 1117, 1301, 1453, 1621, 1789, 1951, 2129, 2311 }, VUN = 8192, VUM = VUN - 1;
struct VrbU { double sr; std::vector<std::vector<float>> b; int w = 0; int len[8] {}; double gn[8] {}, lp[8] {}, dk = 0, g = 0, T = 0, oL = 0, oR = 0; int idle = 1;
  explicit VrbU (double s) : sr (s) {}
  bool set (bool on, double size, double decay, double damp) { T = on ? 1 : 0; if (on && b.empty()) for (int i = 0; i < 8; i++) b.push_back (std::vector<float> (VUN, 0.f));
    for (int i = 0; i < 8; i++) { len[i] = (int) clamp (jround (VUL[i] * size * sr / 48000), 16, VUN - 4); gn[i] = std::pow (10.0, -3.0 * len[i] / (std::max (0.2, decay) * sr)); } dk = 1 - std::exp (-TAU * std::min (damp, sr * 0.45) / sr);
    const bool act = T == 1 || g > 1e-4; if (act && idle) { for (auto& q : b) std::fill (q.begin(), q.end(), 0.f); for (auto& x : lp) x = 0; } idle = act ? 0 : 1; return act; }
  void step (double inL, double inR) { double sum = 0; g += (T - g) * 0.004;
    for (int i = 0; i < 8; i++) { const double x = b[(size_t) i][(size_t) ((w - len[i]) & VUM)]; lp[i] += dk * (x - lp[i]); sum += lp[i]; } sum *= 0.25;
    double L = 0, R = 0; for (int i = 0; i < 8; i++) { const double y = lp[i] - sum; b[(size_t) i][(size_t) w] = (float) (((i & 1) ? inR : inL) * 0.35 * T + y * gn[i]); if (i & 1) R += lp[i]; else L += lp[i]; }
    w = (w + 1) & VUM; oL = L * 0.3 * g; oR = R * 0.3 * g; } };
struct SendFx { std::vector<std::unique_ptr<DlyU>> d; std::vector<std::unique_ptr<VrbU>> v; double lay[16] {}; int act[8] {}; int nAct = 0; double oL = 0, oR = 0, vL = 0, vR = 0; int mk[7] {}; double sn[7] {}, lv[7] {}, rv[7] {};
  struct DI { int on, rt, div, fb, tone, pp, pit, pm, sm, s, l, vrb, gs; } di[5]; struct VI { int on, rt, size, decay, damp, s, l; } vi[2];
  explicit SendFx (double sr) { const char* X[5] = { "_b", "_c", "", "_b", "_c" }; for (int k = 0; k < 5; k++) { d.emplace_back (new DlyU (sr)); const bool pf = k >= 2; const std::string x = X[k]; auto J = [&] (const char* a) { return pidx (std::string (a) + x); };
      if (pf) di[k] = { J ("pdon"), J ("rt_pdl"), J ("pddiv"), J ("pdfb"), J ("pdtone"), J ("pdpp"), J ("pdpit"), J ("pdpm"), J ("pdsm"), J ("spdl"), J ("l_pdly"), J ("pdvrb"), J ("pdgs") };
      else di[k] = { J ("dlyon"), J ("rt_dly"), J ("dlydiv"), J ("dlyfb"), J ("dlytone"), J ("dlypp"), -1, -1, -1, J ("sdly"), J ("l_dly"), -1, -1 }; }
    const char* V[2] = { "_b", "_c" }; for (int k = 0; k < 2; k++) { v.emplace_back (new VrbU (sr)); const std::string x = V[k]; auto J = [&] (const char* a) { return pidx (std::string (a) + x); }; vi[k] = { J ("vrbon"), J ("rt_vrb"), J ("vsize"), J ("vdecay"), J ("vdamp"), J ("svrb"), J ("l_verb") }; } }
  template <class E> bool prep (E& e, double stepBase) { const auto& P = e.P; const auto& S = e.S; bool any = false; nAct = 0; const int xnD = (int) clamp (toI32 (P[I::xn_dly]), 1, 3), xnP = (int) clamp (toI32 (P[I::xn_pdl]), 1, 3), xnV = (int) clamp (toI32 (P[I::xn_vrb]), 1, 3);
    for (int k = 0; k < 5; k++) { const bool pf = k >= 2; const int inst = k < 2 ? k + 1 : k - 2; const bool ok = k < 2 ? inst < xnD : inst < xnP; const auto& D = di[k]; const bool on = ok && P[D.on] >= 1 && toI32 (P[D.rt]) != 0;
      const bool a = pf ? d[(size_t) k]->set (on, P[D.div], S[D.fb], S[D.tone], S[D.pp], stepBase, toI32 (P[D.pit]), toI32 (P[D.pm]), S[D.sm], S[D.gs]) : d[(size_t) k]->set (on, P[D.div], S[D.fb], S[D.tone], S[D.pp], stepBase, 0, 0, 0);
      if (a) { act[nAct++] = k; mk[k] = toI32 (P[D.rt]); sn[k] = S[D.s]; lv[k] = S[D.l]; rv[k] = pf ? S[D.vrb] : 0; any = true; } }
    for (int k = 0; k < 2; k++) { const auto& V = vi[k]; const bool on = k + 1 < xnV && P[V.on] >= 1 && toI32 (P[V.rt]) != 0; const bool a = v[(size_t) k]->set (on, S[V.size], S[V.decay], S[V.damp]);
      if (a) { act[nAct++] = 5 + k; mk[5 + k] = toI32 (P[V.rt]); sn[5 + k] = S[V.s]; lv[5 + k] = S[V.l]; any = true; } }
    if (! any) { oL = 0; oR = 0; vL = 0; vR = 0; } return any; }
  void step() { if (nAct == 0) return; const double* z = lay; double L = 0, R = 0, VL = 0, VR = 0;
    for (int j = 0; j < nAct; j++) { const int k = act[j], m = mk[k]; const double s = sn[k]; double iL = 0, iR = 0; for (int b = 0; b < 8; b++) if (m & (1 << b)) { iL += z[b * 2]; iR += z[b * 2 + 1]; }
      double uL, uR; if (k < 5) { d[(size_t) k]->step (iL * s, iR * s); uL = d[(size_t) k]->oL; uR = d[(size_t) k]->oR; } else { v[(size_t) k - 5]->step (iL * s, iR * s); uL = v[(size_t) k - 5]->oL; uR = v[(size_t) k - 5]->oR; }
      const double gl = uL * lv[k], gr = uR * lv[k]; L += gl; R += gr; if (rv[k] > 0) { VL += gl * rv[k]; VR += gr * rv[k]; } }
    oL = L; oR = R; vL = VL; vR = VR; }
  void reset() { for (auto& u : d) { u->g = 0; u->idle = 1; } for (auto& u : v) { u->g = 0; u->idle = 1; } } };
template <class C> inline void eq8C (int ty, double f, double g, double q, double sr, C& c, int o) { f = std::min (std::max (f, 10.0), sr * 0.45); q = std::max (0.1, (q != 0 && ! std::isnan (q)) ? q : 0.71); const double w = 2 * PI * f / sr, cs = std::cos (w), sn = std::sin (w), A = std::pow (10.0, g / 40), al = sn / (2 * q); double b0, b1, b2, a0, a1, a2;
  if (ty <= 1) { b0 = (1 + cs) / 2; b1 = -(1 + cs); b2 = b0; a0 = 1 + al; a1 = -2 * cs; a2 = 1 - al; } else if (ty >= 6) { b0 = (1 - cs) / 2; b1 = 1 - cs; b2 = b0; a0 = 1 + al; a1 = -2 * cs; a2 = 1 - al; } else if (ty == 3) { b0 = 1 + al * A; b1 = -2 * cs; b2 = 1 - al * A; a0 = 1 + al / A; a1 = -2 * cs; a2 = 1 - al / A; } else if (ty == 4) { b0 = 1; b1 = -2 * cs; b2 = 1; a0 = 1 + al; a1 = -2 * cs; a2 = 1 - al; }
  else { const double sq = 2 * std::sqrt (A) * al; if (ty == 2) { b0 = A * ((A + 1) - (A - 1) * cs + sq); b1 = 2 * A * ((A - 1) - (A + 1) * cs); b2 = A * ((A + 1) - (A - 1) * cs - sq); a0 = (A + 1) + (A - 1) * cs + sq; a1 = -2 * ((A - 1) + (A + 1) * cs); a2 = (A + 1) + (A - 1) * cs - sq; } else { b0 = A * ((A + 1) + (A - 1) * cs + sq); b1 = -2 * A * ((A - 1) + (A + 1) * cs); b2 = A * ((A + 1) + (A - 1) * cs - sq); a0 = (A + 1) - (A - 1) * cs + sq; a1 = 2 * ((A - 1) - (A + 1) * cs); a2 = (A + 1) - (A - 1) * cs - sq; } }
  c[o] = b0 / a0; c[o + 1] = b1 / a0; c[o + 2] = b2 / a0; c[o + 3] = a1 / a0; c[o + 4] = a2 / a0; }
} // namespace mg
