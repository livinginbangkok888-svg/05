#include "../plugin/Source/engine/Dsp2.h"
#include <cstdio>
using namespace mg;
int main () { PStretch p; p.setN (2048); RFilter f (48000); f.configure (1, 2, 1, 900, 0.6, 0.4, 0.8); GRng g (77); double s = 0, sf = 0;
  for (int n = 0; n < 96000; n++) { const double x = std::sin (n * 0.02) * 0.5 + std::sin (n * 0.13) * 0.3; p.step (x, -x, 3.0, false); s += p.oL + p.oR * 0.5; f.run (x, x * 0.7); sf += f.oL - f.oR * 0.3; }
  printf ("ps %.12g rf %.12g grng %.17g %.17g hash %u gq %.17g osc %.17g\n", s, sf, g.next(), g.next(), ggHash (-123456.7), gqH (12, 5, 3), ggOsc (3, 0.49, 0.01)); }
