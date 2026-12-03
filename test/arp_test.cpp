#include "../plugin/Source/engine/Arp.h"
#include <cstdio>
using namespace mg;
struct E { std::vector<double> P, S; double bpm = 131, beat = 0, chord[9] = { 57, 60, 64, 67, 71 }; int chordN = 4; const float* tc[3] {}; int tnf[3] = { 4, 4, 4 }; GGlitch gg { 48000 }; double drKeyOff = 0; int drKeyOn = 0; double rcF[8] {}; void dsHit (int, int, double) {}
  int mipFor (double f) { return (int) std::max (0.0, std::min ((double) NM - 1, std::floor (std::log2 (std::max (1.0, f) / 20)))); }
  double rdT (const float*, int o0, int o1, double ff, double p) { return std::sin (TAU * p) + 0.001 * (o0 % 7) + 0.002 * (o1 % 5) * ff; } };
int main (int argc, char** argv) { const int sc = atoi (argv[1]); E e; e.P.resize (NP); for (int i = 0; i < NP; i++) e.P[(size_t) i] = PD[i].def; auto& P = e.P;
  P[I::ar_on] = 1; P[I::ar_pat] = sc % 13; P[I::ar_src] = sc % 8; P[I::ar_rmode] = sc % 4; P[I::ar_var] = 0.5; P[I::ar_uni] = 3; P[I::ar_ratp] = 0.3; P[I::ar_omode] = sc % 4; P[I::ar_oct] = 2; P[I::ar_glide] = 40; P[I::ar_glp] = 0.5; P[I::ar_rcut] = 0.4; P[I::ar_fenv] = 1; P[I::ar_drive] = 0.2; P[I::ar_ftype] = sc % 3; P[I::ar_evo] = sc % 3;
  for (int s = 0; s < 16; s++) { P[I::ap_s0 + s * 5] = s % 4; P[I::ap_s0 + s * 5 + 1] = s % 5; P[I::ap_s0 + s * 5 + 2] = (s * 3) % 7; P[I::ap_s0 + s * 5 + 3] = s % 2 ? -1 : 2; P[I::ap_s0 + s * 5 + 4] = 1; } P[I::ap_len] = 8; P[I::ap_keep] = 3; P[I::ap_pj] = sc > 12 ? 0.3 : 0; P[I::ap_pgr] = sc > 12 ? 0.3 : 0; P[I::ap_prat] = sc > 12 ? 0.3 : 0;
  e.S = P; Arp a (48000); const int N = 128; std::vector<double> out; for (int b = 0; b < 1200; b++) { if (b == 600) { e.chord[4] = 74; e.chordN = 5; } a.block (e, N); for (int n = 0; n < N; n++) { a.step (e); out.push_back (a.oL); out.push_back (a.oR); } e.beat += N * e.bpm / 60 / 48000; }
  char fn[64]; snprintf (fn, 64, "/tmp/arp_%d.f64", sc); FILE* f = fopen (fn, "rb"); std::vector<double> ref (out.size()); fread (ref.data(), 8, ref.size(), f); fclose (f);
  double md = 0, s = 0; long first = -1; for (size_t i = 0; i < out.size(); i++) { s += std::abs (ref[i]); const double d = std::abs (out[i] - ref[i]); if (d > md) md = d; if (d > 1e-9 && first < 0) first = (long) i; } printf ("arp %d sum %.6g maxdiff %.3g first %ld\n", sc, s, md, first); }
