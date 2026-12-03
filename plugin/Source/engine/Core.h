// N00000 V.59 — motor C++ escrito de cero a partir del motor de la web (tools/engine_ref.js).
// Core: constantes, utilidades e índices. Mismos nombres y mismo orden de operaciones que el JS para que suene igual muestra a muestra.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
#include <array>
#include <string>
#include <unordered_map>
#include <algorithm>
#include "../Params.h"

namespace mg {
static constexpr double TAU = 6.283185307179586, PI = 3.141592653589793;
static const double SYNCB[9] = { 16, 8, 4, 2, 1, 0.5, 0.25, 0.125, 1 };
static const double G24 = 15.848931924611133; // 10^(24/20)
static const double VOWF[5][3] = { { 800, 1150, 2900 }, { 530, 1840, 2480 }, { 350, 2000, 2800 }, { 450, 800, 2830 }, { 325, 700, 2530 } }, VOWG[3] = { 1, 0.5, 0.25 };

// --- índice de un parámetro por nombre (para las tablas que en JS se arman con I['x' + k]) ---
inline int pidx (const std::string& id) {
  static const std::unordered_map<std::string, int> m = [] { std::unordered_map<std::string, int> r; r.reserve (NP * 2); for (int k = 0; k < NP; k++) r[PD[k].id] = k; return r; }();
  auto it = m.find (id); return it == m.end() ? -1 : it->second; }
inline int IJ (const char* p, int k) { return pidx (std::string (p) + std::to_string (k)); }
inline int IJ3 (const char* p, int k, const char* q) { return pidx (std::string (p) + std::to_string (k) + q); }

inline double jround (double x) { return std::floor (x + 0.5); } // Math.round de JS
inline double jsign (double x) { return x > 0 ? 1 : x < 0 ? -1 : x; }
inline double clamp (double v, double a, double b) { return v < a ? a : v > b ? b : v; }
inline double frac (double x) { return x - std::floor (x); }
inline double mtof (double m) { return 440 * std::pow (2.0, (m - 69) / 12); }
inline double pingpong (double v) { v = std::fmod (v, 2.0); if (v < 0) v += 2; return v > 1 ? 2 - v : v; }
inline bool isCont (int k) { const char c = PD[k].kind; return c == 'l' || c == 'e' || c == 'g'; }
// conversión entera como `x | 0` de JS (trunca hacia 0, en 32 bits)
inline int32_t toI32 (double x) { if (! std::isfinite (x)) return 0; const double t = std::trunc (x); const double m = std::fmod (t, 4294967296.0); int64_t v = (int64_t) m; if (v >= 2147483648LL) v -= 4294967296LL; else if (v < -2147483648LL) v += 4294967296LL; return (int32_t) v; }
inline uint32_t toU32 (double x) { return (uint32_t) toI32 (x); }

// --- tablas de efectos por instancia (A/B/C) ---
static const char* const SLK_K[15] = { "eq", "dsp", "ph", "fl", "wid", "drv", "cho", "vow", "blr", "lcut", "his", "lofi", "gat", "ott", "hyp" };
static const std::vector<std::vector<const char*>> SLK_IDS = {
  { "eql", "eqm", "eqh", "eqfl", "eqfm", "eqfh" }, { "fold", "crush", "decim", "dith", "soft", "reso", "xor", "mosh", "rect", "drv", "dspag", "dspon", "aflo", "afhi", "afint" },
  { "phon", "phsync", "phhz", "phmix", "phdep", "phfb" }, { "flon", "flsync", "flhz", "flmix", "fldep", "flfb" }, { "mwidth", "swlo", "swmid", "swhi", "swph" }, { "drive", "dsmode", "dsmix", "dspf", "dsft", "dsff", "dsfq" }, { "chorus" },
  { "vow", "vowp", "vowr", "vowd", "vowq" }, { "blur" }, { "lowcut" }, { "hiss" }, { "lfsr", "lfbit", "lfmix" }, { "grate", "gwid", "gatesync" },
  { "ottmix", "ottdepth", "ottime", "ottin", "ottout", "ottlo", "otthi", "ottgl", "ottgm", "ottgh", "ottup", "ottdn", "ottpow" }, { "hymix", "hyrate", "hydet", "hyuni", "hysize", "hydmix" } };
static const char* const SLSP[16] = { "spon", "spmix", "spgain", "spglide", "spq", "spscan", "spspeed", "splfo", "splfor", "spdir", "spoff", "spmode", "spthr", "spinv", "spfloor", "spdrv" };
static const char* const SCS[9] = { "p", "g1", "g2", "g3", "gg", "ar", "ch", "vx", "fx" };
static const char* const SCT[4] = { "k", "s", "i", "p" };
static const int RKS[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 4 };
struct Tabs {
  std::vector<std::vector<int>> SLX[3]; int RTX[3][15]; int SPX[3][16]; int FWI[16], FWHI[16], SXI[8]; int SCW[4][9];
  Tabs() { const char* J[3] = { "", "_b", "_c" };
    for (int j = 0; j < 3; j++) { SLX[j].resize (15); for (int s = 0; s < 15; s++) { for (auto id : SLK_IDS[(size_t) s]) SLX[j][(size_t) s].push_back (pidx (std::string (id) + J[j])); RTX[j][s] = pidx (std::string ("rt_") + SLK_K[s] + J[j]); }
      for (int s = 0; s < 16; s++) SPX[j][s] = pidx (std::string (SLSP[s]) + J[j]); }
    for (int k = 0; k < 16; k++) { FWI[k] = IJ3 ("fw", k, "_src"); FWHI[k] = IJ3 ("fw", k, "_hold"); } for (int r = 0; r < 8; r++) SXI[r] = IJ3 ("sx", r, "_src");
    for (int t = 0; t < 4; t++) for (int s = 0; s < 9; s++) SCW[t][s] = pidx (std::string ("sc") + SCT[t] + "_" + SCS[s]); } };
inline const Tabs& TB() { static const Tabs t; return t; }

// coeficientes del formante (3 SVF por canal)
template <class SArr, class CArr> inline void vowCoef (const SArr& S, double ph, CArr& C, double sr) {
  const double kq = 1 / S[I::vowq];
  for (int c = 0; c < 2; c++) { const double v = clamp (S[I::vowp] + S[I::vowd] * 2 * std::sin (TAU * (ph + c * 0.25)), 0, 4); const int a = (int) std::min (3.0, std::floor (v)); const double f = v - a;
    for (int b = 0; b < 3; b++) { const double fr = VOWF[a][b] + (VOWF[a + 1][b] - VOWF[a][b]) * f, g = std::tan (PI * std::min (fr, sr * 0.45) / sr), a1 = 1 / (1 + g * (g + kq)); const int o = c * 9 + b * 3; C[o] = a1; C[o + 1] = g * a1; C[o + 2] = g * g * a1; } } }

static const char* const ADST_N[48] = { "pfCut", "pfRes", "scan", "fm", "det", "gfCut", "sep", "mwidth", "blur", "drive", "gdens", "gsize", "gpos", "gspray", "vsize", "dlyfb", "l_gr", "l_verb", "spmix", "swmid", "apos", "bpos", "adet", "bdet", "alvl", "blvl", "vfcut", "vfres", "fmab", "awa", "bwa", "imgmix", "ar_cut", "ar_res", "ar_pos", "ar_lvl", "ar_dens", "ar_var", "ch_cut", "ch_dens", "ch_lvl", "gg_morph", "gg_mdep", "gg_out", "vx_shift", "vx_lvl", "vs_amt", "vs_mix" };
static const double VDEF[35] = { 0, 2, 0.1, 40, 0, 0, 2, 0.1, 50, 12000, 0, 0, 0, 1, 1, 0, 0, 100, 50, 0.2, 0, 2, 0.5, 0, 0, 0, 60, 3, 1, 8000, 0, 100, -1, 45, 100 };
static const int VCN = 35;

// núcleo del sampler: sinc enventanado (Kaiser), SNZ cruces × SNL puntos
static const int SNZ = 8, SNL = 256, SNE = SNZ * SNL; static const double SNMAX = 4;
inline const double* SNT() { static const std::vector<double> t = [] { std::vector<double> v ((size_t) SNE + 2, 0.0); const double beta = 8.0; auto i0 = [] (double x) { double s = 1, u = 1; for (int k = 1; k < 40; k++) { u *= (x / (2 * k)) * (x / (2 * k)); s += u; } return s; }; const double den = i0 (beta);
  for (int i = 0; i < SNE; i++) { const double x = (double) i / SNL, a = PI * x, r = x / SNZ; v[(size_t) i] = (i ? std::sin (a) / a : 1.0) * i0 (beta * std::sqrt (1 - r * r)) / den; } return v; }(); return t.data(); }
static const int NRL = 8192, NRM = NRL - 1;
static const double RTB[9] = { 4, 2, 1, 0.5, 0.25, 0.125, 2.0 / 3, 1.0 / 3, 1.0 / 6 };
static const int NF = 64, HN = 256, NM = 9, TN = 2048, TM = TN - 1, UMAX = 11;
static const double IMK = 3;
static const int SINN = 16384, SINM = SINN - 1, WN = 1024, NV = 9, NG = 40, NSRC = 8, NDST = 12, NAS = 13, NAD = 48, NB = 64, MAPN = 256;
static const int LSQV[4] = { 5, 7, 8, 9 }; static const double GSYNC[6] = { 0, 0.5, 1, 2, 3, 4 }, LBARS[10] = { 8, 4, 2, 1, 0.5, 0.25, 0.1875, 0.125, 0.0625, 0.03125 };
static const int RING = 1 << 19, RM = RING - 1, DLN = 1 << 18, DLM = DLN - 1, D2N = 1 << 18, D2M = D2N - 1, FDN = 1 << 16, FDM = FDN - 1;
static const double ERT0[6] = { 441, 787, 1213, 1693, 2143, 2851 }, ERT1[6] = { 587, 947, 1327, 1789, 2371, 2999 }, ERG[6] = { 0.9, -0.75, 0.6, -0.5, 0.4, -0.3 };
static const double DLYDIV[17] = { 0.5, 0.75, 1, 1.5, 2, 3, 4, 6, 8, 12, 16, 24, 32, 2.0 / 3, 4.0 / 3, 8.0 / 3, 16.0 / 3 };
static const int FLINES[16] = { 1601, 1873, 2143, 2441, 2753, 3079, 3413, 3769, 4133, 4507, 4889, 5279, 5683, 6091, 6511, 6949 }, FAPL[16] = { 227, 263, 293, 337, 379, 421, 461, 503, 547, 593, 631, 677, 719, 761, 809, 853 };
static const std::vector<std::vector<int>> GSETS = { { 0 }, { 0, 12, -12 }, { 0, 12, -12, 7, 19 }, { 0, 12, -12, 7, 19, 24, -24, 5, 14 } };
static const int APL[2][4] = { { 142, 107, 379, 277 }, { 151, 113, 397, 263 } }, BLL[2][4] = { { 337, 521, 773, 1093 }, { 353, 547, 809, 1129 } };
static const int MRL[8] = { 1553, 1871, 2213, 2617, 1627, 1949, 2309, 2731 };
/* ADI[48] viene de Params.h (generado) */
static const double SQCYC[5] = { 2, 4, 8, 16, 32 }, SQDIV[6] = { 1, 0.5, 1.0 / 3, 0.25, 1.0 / 6, 0.125 }; static const int SQMAXO = 32, SQV = 32; static const double BNA = 0.0875 / 343;
template <class B> inline double sqHerm (const B& Bf, double p) { const int i = (int) p; const double f = p - i, xm = Bf[i - 1], x0 = Bf[i], x1 = Bf[i + 1], x2 = Bf[i + 2], c1 = 0.5 * (x1 - xm), c2 = xm - 2.5 * x0 + 2 * x1 - 0.5 * x2, c3 = 0.5 * (x2 - xm) + 1.5 * (x0 - x1); return ((c3 * f + c2) * f + c1) * f + x0; }
inline double bnAlpha (double th) { return 1.05 + 0.95 * std::cos (th / (5 * PI / 6) * PI); }
inline double bnWrap (double a) { a = a - TAU * std::floor ((a + PI) / TAU); return a < 0 ? -a : a; }

// Math.imul y desplazamientos de 32 bits como en JS
inline int32_t imul (int32_t a, int32_t b) { return (int32_t) ((uint32_t) a * (uint32_t) b); }
struct Rng { int32_t a; explicit Rng (double s = 0) : a (toI32 (s)) {}
  double next() { a = (int32_t) ((uint32_t) a + 0x6D2B79F5u); const int32_t x = a; int32_t t = imul (x ^ (int32_t) ((uint32_t) x >> 15), 1 | x); t = (int32_t) ((uint32_t) t + (uint32_t) imul (t ^ (int32_t) ((uint32_t) t >> 7), 61 | t)) ^ t; return (double) ((uint32_t) (t ^ (int32_t) ((uint32_t) t >> 14))) / 4294967296.0; } };
struct SRnd { Rng* r = nullptr; double a = 0, b = 0, t = 0, mul = 1; SRnd() {} SRnd (Rng& rr, double m) : r (&rr) { a = r->next() * 2 - 1; b = r->next() * 2 - 1; t = r->next(); mul = m; }
  double step (double x) { t += x * mul; if (t >= 1) { t = t > 2 ? 0 : t - 1; a = b; b = r->next() * 2 - 1; } return a + (b - a) * (0.5 - 0.5 * std::cos (PI * t)); } };
}
