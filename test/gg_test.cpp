#include "../plugin/Source/engine/GGlitch.h"
#include <cstdio>
#include <cmath>
using namespace mg;
struct E { std::vector<double> P, S; double bpm = 123, beat = 0, chord[9] = { 57, 60, 64, 67, 71 }; int chordN = 5; double drKeyOff = 0; int drKeyOn = 0; double rcF[8] {}; void dsHit (int, int, double) {} };
int main (int argc, char** argv) { const int sc = atoi (argv[1]); const double sr = 48000; E e; e.P.resize (NP); for (int i = 0; i < NP; i++) e.P[(size_t) i] = PD[i].def; auto& P = e.P;
  GGlitch g (sr); const bool dm = sc >= 2;
  if (! dm) { P[I::gg_on] = 1; P[I::gg_gl] = 1; P[I::gg_gr] = 1; P[I::gg_cx] = sc ? 0.8 : 0.5; P[I::gg_trig] = sc ? 1 : 0; P[I::gg_rate] = 12; P[I::gg_pal] = sc ? 1 : 0; P[I::gg_ratch] = 3; P[I::gg_ratp] = 0.5; P[I::gg_motion] = 0.6; }
  else { std::vector<double> kit (GDKN * 8); for (int t = 0; t < 8; t++) for (int k = 0; k < GDKN; k++) kit[(size_t) (t * GDKN + k)] = g.dk[(size_t) (t * GDKN + k)];
    for (int t = 0; t < 8; t++) { kit[(size_t) (t * GDKN)] = ((sc - 2) * 8 + t) % 46; kit[(size_t) (t * GDKN + 6)] = 0.2 + 0.1 * t; kit[(size_t) (t * GDKN + 3)] = 1 + (t % 3); kit[(size_t) (t * GDKN + 2)] = 120 + t * 40; if (sc == 7) { kit[(size_t) (t * GDKN + 8)] = 0.3; kit[(size_t) (t * GDKN + 28)] = 0.5; kit[(size_t) (t * GDKN + 23)] = 3; kit[(size_t) (t * GDKN + 24)] = 0.5; kit[(size_t) (t * GDKN + 25)] = 20; kit[(size_t) (t * GDKN + 30)] = 1; } }
    g.setDKit (kit); std::vector<float> A ((size_t) GDPL, 0.f); A[0] = 16; for (int t = 0; t < 8; t++) for (int s = 0; s < 16; s++) { if (((s * 3 + t * 5) % 7) < 3) { const int o = GDH + (t * GDST + s) * GDSF; A[(size_t) o] = (float) (0.5 + 0.05 * s); A[(size_t) o + 1] = 100; if (s == 6) A[(size_t) o + 6] = 3; if (s == 11 && sc == 7) { A[(size_t) o + 11] = 8; A[(size_t) o + 7] = 2; A[(size_t) o + 5] = 1; } if (s == 13) A[(size_t) o + 19] = 0.2f; } }
    std::vector<double> Ad (A.begin(), A.end()); g.setDPat (0, Ad); P[I::gd_play] = 0; if (sc == 7) { P[I::dl_add] = 0.4; P[I::dl_chaos] = 0.5; P[I::dl_pp] = 0.5; P[I::dl_rcut] = 0.5; P[I::gd_vary] = 0.6; } g.isDr = sc == 6 ? 0 : 1; }
  e.S = P; const int N = 128; std::vector<double> out; for (int b = 0; b < 1500; b++) { e.S = P; if (dm) { g.dmode = 1; g.dblock (e, N); } else g.block (e, N); g.scan(); for (int n = 0; n < N; n++) { g.step (std::sin (n * 0.05) * 0.1, 0); out.push_back (g.xL + g.gL); out.push_back (g.xR + g.gR); } e.beat += N * e.bpm / 60 / sr; }
  char fn[64]; snprintf (fn, 64, "/tmp/gg_js_%d.f64", sc); FILE* f = fopen (fn, "rb"); std::vector<double> ref (out.size()); fread (ref.data(), 8, ref.size(), f); fclose (f);
  double s = 0, md = 0; size_t at = 0; for (size_t i = 0; i < out.size(); i++) { s += std::abs (out[i]); const double d = std::abs (out[i] - ref[i]); if (d > md) { md = d; at = i; } if (md > 1e-6 && ! at) at = i; }
  size_t first = 0; for (size_t i = 0; i < out.size(); i++) if (std::abs (out[i] - ref[i]) > 1e-9) { first = i; break; }
  printf ("cpp %d sum %.12g maxdiff %.3g at %zu first>1e-9 at %zu\n", sc, s, md, at, first); }
