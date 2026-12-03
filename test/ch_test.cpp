#include "../plugin/Source/engine/Chops.h"
#include <cstdio>
using namespace mg;
struct E { std::vector<double> P, S; double bpm = 117, beat = 0, chord[9] = { 57, 60, 64, 67 }; int chordN = 4; };
int main (int, char** argv) { const int sc = atoi (argv[1]); const double sr = 48000; E e; e.P.resize (NP); for (int i = 0; i < NP; i++) e.P[(size_t) i] = PD[i].def; auto& P = e.P;
  P[I::ch_on] = 1; P[I::ch_rmode] = sc % 5; P[I::ch_pick] = sc % 5; P[I::ch_smode] = sc % 3; P[I::ch_pmode] = sc % 5; P[I::ch_oct] = sc % 2; P[I::ch_rev] = 0.3; P[I::ch_stut] = 0.3; P[I::ch_var] = 0.4; P[I::ch_evo] = sc % 3; P[I::ch_seq] = sc >= 10 ? 1 : 0; P[I::ch_dens] = 0.7;
  for (int s = 0; s < 16; s++) { const int q = I::cq0 + s * 7; P[q] = s % 6; P[q + 1] = s % 3 ? 100 : 60; P[q + 2] = s % 16; P[q + 3] = (s % 5) - 2; P[q + 4] = s % 3; P[q + 5] = s % 4; P[q + 6] = s == 5 ? 1 : 0; }
  const int n = 96000; std::vector<float> L (n), R (n); for (int i = 0; i < n; i++) { const double t = i / sr; L[i] = (float) (std::sin (t * 440 * 6.28) * std::exp (-((i % 12000) / 3000.0))); R[i] = (float) (std::sin (t * 330 * 6.28) * std::exp (-((i % 9000) / 2000.0))); }
  e.S = P; Chops c (sr); c.setSample (L, R, n); std::vector<double> out; for (int b = 0; b < 1000; b++) { c.block (e, 128); for (int k = 0; k < 128; k++) { c.step(); out.push_back (c.oL); out.push_back (c.oR); } e.beat += 128 * e.bpm / 60 / sr; }
  char fn[64]; snprintf (fn, 64, "/tmp/ch_%d.f64", sc); FILE* f = fopen (fn, "rb"); std::vector<double> ref (out.size()); fread (ref.data(), 8, ref.size(), f); fclose (f);
  double md = 0, s = 0; long first = -1; for (size_t i = 0; i < out.size(); i++) { s += std::abs (ref[i]); const double d = std::abs (out[i] - ref[i]); if (d > md) md = d; if (d > 1e-9 && first < 0) first = (long) i; } printf ("ch %d sum %.6g maxdiff %.3g first %ld\n", sc, s, md, first); }
