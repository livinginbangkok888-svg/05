// Render del motor C++ para cada escenario y comparación con la referencia de la web.
#include "../plugin/Source/engine/MgEngine.h"
#include <cstdio>
#include <fstream>
#include <sstream>
using namespace mg;
int main() { std::ifstream f ("scen.json"); std::stringstream ss; ss << f.rdbuf(); const Json S = Json::parse (ss.str());
  for (size_t si = 0; si < S.size(); si++) { const Json& s = S[si]; auto e = std::make_unique<Engine> (48000); for (auto& kv : s["p"].obj) e->setParam (pidx (kv.first), kv.second.d()); for (size_t q = 0; q < s["msg"].size(); q++) e->applyMsg (s["msg"][q]);
    const int N = (int) jround (s["secs"].d() * 48000 / 128); float L[128], R[128]; std::vector<float> o ((size_t) N * 256);
    for (int b = 0; b < N; b++) { const Json& ev = s["ev"]; for (size_t k = 0; k < ev.size(); k++) if (ev[k][0].i() == b) { if (ev[k][1].str == "on") e->noteOn (ev[k][2].d(), ev[k][3].d()); else e->noteOff (ev[k][2].d()); }
      e->process (L, R, 128); for (int i = 0; i < 128; i++) { o[(size_t) (b * 256 + 2 * i)] = L[i]; o[(size_t) (b * 256 + 2 * i + 1)] = R[i]; } }
    std::ifstream rf ("out/" + s["name"].str + ".js.f32", std::ios::binary); std::vector<float> ref (o.size()); rf.read ((char*) ref.data(), (std::streamsize) (ref.size() * 4));
    double md = 0, pk = 0; long first = -1; for (size_t i = 0; i < o.size(); i++) { const double d = std::abs ((double) o[i] - ref[i]); if (d > md) md = d; if (d > 1e-5 && first < 0) first = (long) i; pk = std::max (pk, (double) std::abs (ref[i])); }
    printf ("%-10s peak %.4f maxdiff %.3g first %ld\n", s["name"].str.c_str(), pk, md, first); } }
