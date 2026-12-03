#include "../plugin/Source/engine/EkTrk.h"
#include <cstdio>
using namespace mg;
int main() { const double sr = 48000; std::vector<double> o; for (int sc = 0; sc < 12; sc++) { EkTrk t (sr); double v[24] {}; v[0] = sc == 11 ? 0 : 1; v[1] = 0.3; v[2] = 7; v[3] = 900; v[4] = sc % 2 ? 6 : 0; v[5] = 1; v[6] = sc % 7; v[7] = 600; v[8] = 0.4; v[9] = 0.6; v[10] = sc % 3 == 0 ? 1 : 0; v[11] = sc % 4 == 1 ? 0.5 : 0; v[12] = sc % 5 == 2 ? 0.5 : 0; v[13] = sc % 3; v[14] = 0.3 + 0.05 * sc; v[15] = 0.2; v[16] = 0.3; v[17] = sc % 2; v[18] = sc % 4; v[19] = 0.7; v[20] = 0.6; v[21] = 0.5; v[22] = 0.6; v[23] = sc == 7 ? 8000 : 0;
    double L[128], R[128], e0[128], e1[128], r0[128], r1[128]; double* sE[2] = { e0, e1 }; double* sR[2] = { r0, r1 };
    for (int b = 0; b < 300; b++) { if (b == 150 && sc == 10) v[0] = 0; for (int n = 0; n < 128; n++) { const int i = b * 128 + n; L[n] = std::sin (i * 0.013) * 0.7 + ((i % 5000) < 10 ? 0.9 : 0); R[n] = std::sin (i * 0.019) * 0.5; e0[n] = e1[n] = r0[n] = r1[n] = 0; } t.run (L, R, 128, v, sE, sR, 110); for (int n = 0; n < 128; n++) { o.push_back (L[n]); o.push_back (R[n]); o.push_back (e0[n]); o.push_back (r1[n]); } } }
  FILE* fp = fopen ("/tmp/ek.f64", "rb"); std::vector<double> ref (o.size()); if (fread (ref.data(), 8, ref.size(), fp)) {} fclose (fp);
  double md = 0, s = 0; long first = -1; for (size_t i = 0; i < o.size(); i++) { s += std::abs (ref[i]); const double d = std::abs (o[i] - ref[i]); if (d > md) md = d; if (d > 1e-9 && first < 0) first = (long) i; } printf ("ektrk sum %.6g maxdiff %.3g first %ld\n", s, md, first); }
