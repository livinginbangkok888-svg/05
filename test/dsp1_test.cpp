#include "../plugin/Source/engine/Dsp1.h"
#include <cstdio>
using namespace mg;
int main () { const double sr = 48000; Ott o (sr); Bin b (sr); b.target (true, 1, 0.3, 0.6, true, 0.2, 0.3, 0.1, 0.2, 128); double q[10] = { 1, 0.8, 0.5, 1.2, 1.0, 1.4, 1.0, 0.8, 1, 1 };
  double so = 0, sb = 0; for (int n = 0; n < 48000; n++) { if (n % 128 == 0) o.setF (88 + n * 0.001, 2500); const double x = std::sin (n * 0.031) * 0.7 + std::sin (n * 0.37) * 0.2; o.process (x, x * 0.9, q); so += o.oL * 1.3 + o.oR; b.iL = x; b.iR = -x * 0.5; b.step(); sb += b.OL + b.OR * 0.7; if (n == 1000 || n == 47999) printf ("%d ott %.15g %.15g bin %.15g %.15g\n", n, o.oL, o.oR, b.OL, b.OR); }
  printf ("sum ott %.12g bin %.12g\n", so, sb); }
