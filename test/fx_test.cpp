#include "../plugin/Source/engine/Fx2.h"
#include <cstdio>
#include <map>
using namespace mg;
struct E { std::vector<double> P, S; double bpm = 120, beat = 0, chord[9] = { 57, 60, 64, 67 }; int chordN = 4; const uint8_t* mapB; };
int main() { const double sr = 48000; E e; e.P.resize (NP); for (int i = 0; i < NP; i++) e.P[(size_t) i] = PD[i].def; auto set = [&] (std::string k, double v) { e.P[(size_t) pidx (k)] = v; };
  set ("vs_pit", 5); set ("vs_jit", 0.4); set ("vx_harm", 8); set ("vx_unv", 0.5); set ("vx_car", 1); set ("vx_det", 10); set ("rt_sp_b", 5); set ("xn_dly", 3); set ("xn_pdl", 3); set ("xn_vrb", 3);
  for (std::string x : { "_b", "_c" }) { set ("dlyon" + x, 1); set ("rt_dly" + x, 3); set ("vrbon" + x, 1); set ("rt_vrb" + x, 5); set ("pdon" + x, 1); set ("rt_pdl" + x, 6); set ("pdpit" + x, 7); set ("pdsm" + x, 0.4); }
  set ("pdon", 1); set ("rt_pdl", 1); set ("pdpit", -5);
  set ("spon_b", 1); set ("spmix_b", 0.8); set ("spspeed_b", 0.3); set ("splfo_b", 0.2); set ("splfor_b", 0.5); set ("spmode_b", 1); set ("spgain_b", 2);
  std::vector<uint8_t> mapB (65536); for (int i = 0; i < 65536; i++) mapB[(size_t) i] = (uint8_t) ((i * 37 + ((i >> 8) * 11)) & 255); e.mapB = mapB.data(); e.S = e.P;
  PShift ps; ps.setup (7, 0.4, sr); VStr vs (sr); vs.block (e.P, e.S); Vox vx (sr); SpecSlot sp (sr, 1); SendFx sf (sr); std::vector<double> o;
  for (int b = 0; b < 800; b++) { vx.block (e, 128); sp.block (e, 128); sf.prep (e, 6000); for (int n = 0; n < 128; n++) { const int i = b * 128 + n; const double x = std::sin (i * 0.031) * std::sin (i * 0.0007) + ((i % 4000) < 20 ? 0.8 : 0);
      ps.run (x, -x * 0.5); vs.step (x, x * 0.3); vx.step (x); sp.run (x, x * 0.7); for (int k = 0; k < 16; k++) sf.lay[k] = x * (k + 1) * 0.05; sf.step();
      double a[12] = { ps.oL, ps.oR, vs.oL, vs.oR, vx.oL, vx.oR, sp.wL, sp.wR, sf.oL, sf.oR, sf.vL, sf.vR }; for (double q : a) o.push_back (q); } }
  FILE* f = fopen ("/tmp/fx.f64", "rb"); std::vector<double> ref (o.size()); fread (ref.data(), 8, ref.size(), f); fclose (f);
  const char* nm[6] = { "pshift", "vstr", "vox", "spec", "sendfx", "sendvrb" }; for (int c = 0; c < 6; c++) { double md = 0, s = 0; long first = -1; for (size_t i = (size_t) c * 2; i < o.size(); i += 12) for (int k = 0; k < 2; k++) { const double d = std::abs (o[i + (size_t) k] - ref[i + (size_t) k]); s += std::abs (ref[i + (size_t) k]); if (d > md) md = d; if (d > 1e-9 && first < 0) first = (long) (i / 12); } printf ("%-8s sum %.6g maxdiff %.3g first %ld\n", nm[c], s, md, first); } }
