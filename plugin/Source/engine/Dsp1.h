// Biquad, binaural y OTT — traducción directa de la web.
#pragma once
#include "Core.h"
namespace mg {
struct Biquad {
  double x1 = 0, x2 = 0, y1 = 0, y2 = 0, b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
  inline double process (double x) { const double y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2; x2 = x1; x1 = x; y2 = y1; y1 = y; return y; }
  inline void tick (double x) { const double y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2; x2 = x1; x1 = x; y2 = y1; y1 = y; }
  void lowShelf (double f, double sr, double g) { f = clamp (f, 1, sr * 0.49); const double A = std::pow (10.0, g / 40), w = TAU * f / sr, al = std::sin (w) / 2 * std::sqrt (2.0), c = std::cos (w), q = 2 * std::sqrt (A) * al, a0 = (A + 1) + (A - 1) * c + q;
    b0 = A * ((A + 1) - (A - 1) * c + q) / a0; b1 = 2 * A * ((A - 1) - (A + 1) * c) / a0; b2 = A * ((A + 1) - (A - 1) * c - q) / a0; a1 = -2 * ((A - 1) + (A + 1) * c) / a0; a2 = ((A + 1) + (A - 1) * c - q) / a0; }
  void peaking (double f, double sr, double g) { f = clamp (f, 1, sr * 0.49); const double A = std::pow (10.0, g / 40), w = TAU * f / sr, al = std::sin (w) / 2, c = std::cos (w), a0 = 1 + al / A;
    b0 = (1 + al * A) / a0; b1 = -2 * c / a0; b2 = (1 - al * A) / a0; a1 = -2 * c / a0; a2 = (1 - al / A) / a0; }
  void highShelf (double f, double sr, double g) { f = clamp (f, 1, sr * 0.49); const double A = std::pow (10.0, g / 40), w = TAU * f / sr, al = std::sin (w) / 2 * std::sqrt (2.0), c = std::cos (w), q = 2 * std::sqrt (A) * al, a0 = (A + 1) - (A - 1) * c + q;
    b0 = A * ((A + 1) + (A - 1) * c + q) / a0; b1 = -2 * A * ((A - 1) + (A + 1) * c) / a0; b2 = A * ((A + 1) + (A - 1) * c - q) / a0; a1 = 2 * ((A - 1) - (A + 1) * c) / a0; a2 = ((A + 1) - (A - 1) * c - q) / a0; }
  void lowpass (double f, double sr, double q) { f = clamp (f, 1, sr * 0.49); const double w = TAU * f / sr, al = std::sin (w) / (2 * q), c = std::cos (w), a0 = 1 + al;
    b0 = (1 - c) / 2 / a0; b1 = (1 - c) / a0; b2 = b0; a1 = -2 * c / a0; a2 = (1 - al) / a0; }
  void highpass (double f, double sr, double q) { f = clamp (f, 1, sr * 0.49); const double w = TAU * f / sr, al = std::sin (w) / (2 * q), c = std::cos (w), a0 = 1 + al;
    b0 = (1 + c) / 2 / a0; b1 = -(1 + c) / a0; b2 = b0; a1 = -2 * c / a0; a2 = (1 - al) / a0; }
};
inline double LNC (double x) { const double a = x < 0 ? -x : x; return a + std::log1p (std::exp (-2 * a)) - 0.6931471805599453; }
inline double SOFTP (double x, double w) { return x > 20 * w ? x : w * std::log1p (std::exp (x / w)); }

struct Bin {
  double sr, iL = 0, iR = 0; double B[2][128] {}; int W = 0; double X = 0, Y = 0, PX = 0, PY = 0.25, M = 0; double Z[12] {}, K[26] {}; int Cnt = 0; double OX = 0, OY = 0, OL = 0, OR = 0, Hc, TX = 0, TY = 0, T = 0;
  explicit Bin (double s) : sr (s) { Hc = 1 - std::exp (-TAU * 3500 / sr); }
  void target (bool on, double mix, double x, double y, bool aut, double xr, double xa, double yr, double ya, int N) { double tx = x, ty = y; T = on ? mix : 0;
    if (aut) { PX = frac (PX + xr * N / sr); PY = frac (PY + yr * N / sr); tx += xa * std::sin (TAU * PX); ty += ya * std::sin (TAU * PY); }
    const double rr = std::sqrt (tx * tx + ty * ty); if (rr > 1) { tx /= rr; ty /= rr; } TX = tx; TY = ty; OX = tx; OY = ty; }
  bool step() { const double l = iL, r = iR; M += (T - M) * 0.0015; if (M > 1e-4) { if ((Cnt++ & 15) == 0) { X += (TX - X) * 0.15; Y += (TY - Y) * 0.15; coef(); } proc (l, r); return true; }
    if (Cnt) { Cnt = 0; std::memset (B, 0, sizeof B); std::memset (Z, 0, sizeof Z); } return false; }
  void coef() { const double x = X, y = Y, az = std::atan2 (x, y), rr = std::min (1.0, std::sqrt (x * x + y * y)), w = PI / 6 * (1 - 0.6 * rr), tk = 2 * sr / (2 * 343 / 0.0875);
    for (int s = 0; s < 2; s++) { const double as = az + (s ? w : -w), lat = std::asin (clamp (std::sin (as), -1, 1)), itd = BNA * (lat + std::sin (lat)), cs = std::cos (as), G = std::pow (10.0, (1.5 * std::max (0.0, cs) - 7 * std::max (0.0, -cs)) / 20);
      K[24 + s] = G; for (int e = 0; e < 2; e++) { const int o = (s * 2 + e) * 6; const double th = bnWrap (as + (e ? -PI / 2 : PI / 2)), al = bnAlpha (th), d = 1 + tk;
        K[o] = 2 + (e ? std::max (0.0, -itd) : std::max (0.0, itd)) * sr; K[o + 1] = (1 + al * tk) / d; K[o + 2] = (1 - al * tk) / d; K[o + 3] = (1 - tk) / d; } } }
  void proc (double l, double r) { const int w = W; const double cl = Hc; B[0][w] = l; B[1][w] = r; double eL = 0, eR = 0;
    for (int s = 0; s < 2; s++) { const double* buf = B[s]; const double G = K[24 + s]; for (int e = 0; e < 2; e++) { const int o = (s * 2 + e) * 6, zo = (s * 2 + e) * 3; double rp = w - K[o]; if (rp < 1) rp += 128; const int i0 = toI32 (rp); const double f = rp - i0, xm = buf[(i0 - 1) & 127], x0 = buf[i0 & 127], x1 = buf[(i0 + 1) & 127], x2 = buf[(i0 + 2) & 127];
        const double xd = ((((0.5 * (x2 - xm) + 1.5 * (x0 - x1)) * f + (xm - 2.5 * x0 + 2 * x1 - 0.5 * x2)) * f + 0.5 * (x1 - xm)) * f) + x0;
        Z[zo] += cl * (xd - Z[zo]); const double sh = xd + (G - 1) * (xd - Z[zo]); const double y = K[o + 1] * sh + K[o + 2] * Z[zo + 1] - K[o + 3] * Z[zo + 2]; Z[zo + 1] = sh; Z[zo + 2] = y; if (e) eR += y; else eL += y; } }
    W = (w + 1) & 127; OL = eL * 0.72; OR = eR * 0.72; }
};

struct Ott {
  double sr; Biquad bq[24]; double pw[3] {}, gd[3] {}, gs[3] {}, lv[3] = { -120, -120, -120 }, lg = 1, f1 = -1, f2 = -1, c1 = -1, c2 = -1, oL = 0, oR = 0, B[6] {};
  double px[6] {}, dcx[6] {}, dcy[6] {}, dS[3] {}, gB[3] = { 1, 1, 1 }, inS = 1, outS = 1, mixS = 0; int init = 0;
  double ka, kr, kz, kg, kdc, kpw[3], att[3] = { 0.026, 0.016, 0.009 }, rel[3] = { 0.14, 0.28, 0.19 };
  double k1 = NAN, k2 = NAN, kS = NAN, kA[3] {}, kR[3] {}; bool hasBP = false; double bP[3] {}, bV[3] {};
  explicit Ott (double s) : sr (s) { ka = 1 - std::exp (-1 / (0.003 * sr)); kr = 1 - std::exp (-1 / (0.12 * sr)); kz = 1 - std::exp (-1 / (0.012 * sr)); kg = 1 - std::exp (-1 / (0.004 * sr)); kdc = 1 - std::exp (-TAU * 20 / sr);
    const double T[3] = { 0.025, 0.015, 0.008 }; for (int k = 0; k < 3; k++) kpw[k] = 1 - std::exp (-1 / (T[k] * sr)); }
  static double lim (double x) { const double a = x < 0 ? -x : x; if (a <= 0.5) return x; const double y = 0.5 + 0.2 * std::tanh ((a - 0.5) / 0.2); return x < 0 ? -y : y; }
  void clear() { lg = 1; for (int k = 0; k < 3; k++) { pw[k] = gd[k] = gs[k] = 0; } for (int k = 0; k < 6; k++) { px[k] = dcx[k] = dcy[k] = 0; } oL = oR = 0; init = 0; for (auto& b : bq) b.x1 = b.x2 = b.y1 = b.y2 = 0; }
  void setF (double F1, double F2) { f1 = F1; f2 = F2; if (c1 < 0) { c1 = F1; c2 = F2; } else { c1 += (F1 - c1) * 0.25; c2 += (F2 - c2) * 0.25; if (std::abs (F1 - c1) < F1 * 0.0005) c1 = F1; if (std::abs (F2 - c2) < F2 * 0.0005) c2 = F2; }
    const double a = c1, b = c2, q = std::sqrt (0.5); if (a == k1 && b == k2) return; k1 = a; k2 = b;
    for (int c = 0; c < 2; c++) { const int o = c * 12; for (int k = 0; k < 2; k++) { bq[o + k].lowpass (a, sr, q); bq[o + 2 + k].highpass (a, sr, q); bq[o + 4 + k].lowpass (b, sr, q); bq[o + 6 + k].highpass (b, sr, q); bq[o + 8 + k].lowpass (b, sr, q); bq[o + 10 + k].highpass (b, sr, q); } } }
  template <class Q> void process (double l, double r, const Q& q) {
    const double mix = q[0], depth = q[1], upOn = q[8], dnOn = q[9];
    if (! init) { inS = q[3]; outS = q[4] * (1 + depth); for (int k = 0; k < 3; k++) gB[k] = q[5 + k]; init = 1; }
    inS += (q[3] - inS) * kz; outS += (q[4] * (1 + depth) - outS) * kz; const double xs0 = l * inS, xs1 = r * inS;
    for (int c = 0; c < 2; c++) { const int o = c * 12; const double x = c ? xs1 : xs0;
      const double lo = bq[o + 1].process (bq[o].process (x)), rest = bq[o + 3].process (bq[o + 2].process (x)), mid = bq[o + 5].process (bq[o + 4].process (rest)), hi = bq[o + 7].process (bq[o + 6].process (rest));
      const double l1_ = bq[o + 9].process (bq[o + 8].process (lo)), l2_ = bq[o + 11].process (bq[o + 10].process (lo)), low = l1_ + l2_;
      B[c * 3] = low; B[c * 3 + 1] = mid; B[c * 3 + 2] = hi; }
    const double s = 0.25 + 1.5 * q[2]; double yl = 0, yr = 0;
    if (! hasBP) { hasBP = true; for (int k = 0; k < 3; k++) { bP[k] = NAN; bV[k] = 0; } }
    for (int k = 0; k < 3; k++) { gB[k] += (q[5 + k] - gB[k]) * kz; const double gb = gB[k], pb = inS * gb; double boost; if (pb == bP[k]) boost = bV[k]; else { boost = 20 * std::log10 (std::max (1e-4, pb)); bP[k] = pb; bV[k] = boost; }
      dS[k] += (std::min (1.0, std::max (0.0, boost / 14)) - dS[k]) * kz; const double d = dS[k]; double bl = B[k] * gb, br = B[3 + k] * gb;
      if (d > 1e-4) { const double kd = 1 + 3 * d, bs = 0.2 * d, tb = std::tanh (bs), ik = 1 / kd; for (int c = 0; c < 2; c++) { const double x = c ? br : bl, u = x * kd, p = px[k * 2 + c]; px[k * 2 + c] = u; const double du = u - p; double y;
          if (std::abs (du) > 1e-5) { const double ua = u + bs, pa = p + bs, ua_ = ua < 0 ? -ua : ua, pa_ = pa < 0 ? -pa : pa; y = ((ua_ + std::log1p (std::exp (-2 * ua_)) - 0.6931471805599453) - (pa_ + std::log1p (std::exp (-2 * pa_)) - 0.6931471805599453)) / du; } else y = std::tanh ((u + p) * 0.5 + bs);
          y = (y - tb) * ik; const int i2 = k * 2 + c; dcx[i2] += (y - dcx[i2]) * kdc; const double w = y - dcx[i2]; const double ov = x + (w - x) * d; if (c) br = ov; else bl = ov; } }
      else { px[k * 2] = bl * 1; px[k * 2 + 1] = br * 1; }
      pw[k] += ((bl * bl + br * br) * 0.5 - pw[k]) * kpw[k]; const double L = 10 * std::log10 (pw[k] + 1e-12); lv[k] = L;
      const double sx1_ = L + 22, sx2_ = -36 - L, dn = dnOn ? (sx1_ > 80 ? sx1_ : 4 * std::log1p (std::exp (sx1_ / 4))) * 0.88 : 0, upf = std::min (1.0, std::max (0.0, (L + 84) / 16)), upf2 = upf * upf * (3 - 2 * upf), up = upOn ? std::min (18.0, (sx2_ > 80 ? sx2_ : 4 * std::log1p (std::exp (sx2_ / 4))) * 0.75) * upf2 : 0, tg = depth * (up - dn);
      if (! (kS == s)) { kS = s; for (int j = 0; j < 3; j++) { kA[j] = 1 - std::exp (-1 / (att[j] * s * sr)); kR[j] = 1 - std::exp (-1 / (rel[j] * s * sr)); } }
      const double kk = tg < gd[k] ? kA[k] : kR[k]; gd[k] += (tg - gd[k]) * kk; gs[k] += (gd[k] - gs[k]) * kg; const double g = std::exp (gs[k] * 0.11512925);
      yl += bl * g; yr += br * g; }
    yl *= outS; yr *= outS; { const double pk = std::max (std::abs (yl), std::abs (yr)), want = pk > 0.5 ? 0.5 / pk : 1; lg += (want - lg) * (want < lg ? ka : kr); yl = lim (yl * lg); yr = lim (yr * lg); }
    oL = l + (yl - l) * mix; oR = r + (yr - r) * mix; }
};
}
