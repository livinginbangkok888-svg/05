#include "../plugin/Source/engine/Core.h"
#include <cstdio>
int main () { mg::Rng r (12345); for (int i = 0; i < 5; i++) printf ("%.17g\n", r.next()); mg::Rng q (-7); printf ("%.17g\n", q.next()); printf ("SNT %.17g %.17g\n", mg::SNT()[3], mg::SNT()[1000]); printf ("ADI %d %d TB %d %d\n", mg::ADI[0], mg::ADI[47], mg::TB().RTX[1][3], mg::TB().SCW[3][8]); }
