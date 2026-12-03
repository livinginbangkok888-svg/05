import sys
p='/home/claude/vst/N00000-V59/plugin/Source/engine/GGlitch.h'; s=open(p).read()
def rep(o,n):
    global s
    assert s.count(o)==1,(s.count(o),o[:80]); s=s.replace(o,n)
rep("double dgid = 0, cgid = 0, cq0 = 0;","double dgid = 0, cgid = 0, cq0 = 0; struct DQ { int t, o; double vel, pit, dm, cut, fm; int sv; double so, th, gid, q0; }; std::vector<DQ> dq; int blkN = 0; double rqB = 0;")
rep("template <class E> void dfire (E& e, int t, int o, double vel, double pit, double dm = 1, double cut = 0, double fm = 1, int sv = 0, double so = 0, double th = 0) {",
    "template <class E> void dfire (E& e, int t, int o, double vel, double pit, double dm = 1, double cut = 0, double fm = 1, int sv = 0, double so = 0, double th = 0) { if (blkN > 0 && o >= blkN) { if (dq.size() < 512) dq.push_back (DQ { t, o, vel, pit, dm, cut, fm, sv, so, th, cgid, cq0 }); return; }")
rep("template <class E> void dblock (E& e, int N) { ",
    "template <class E> void dblock (E& e, int N) { if (dq.capacity() < 512) dq.reserve (512); if (! dq.empty()) { if (std::abs (e.beat - rqB) > 1e-6) dq.clear(); else { const int pn = blkN; const double g0 = cgid, c0 = cq0; blkN = N; size_t w = 0; for (size_t i = 0; i < dq.size(); i++) { DQ a = dq[i]; a.o -= pn; if (a.o < N) { cgid = a.gid; cq0 = a.q0; dfire (e, a.t, std::max (0, a.o), a.vel, a.pit, a.dm, a.cut, a.fm, a.sv, a.so, a.th); } else dq[w++] = a; } dq.resize (w); cgid = g0; cq0 = c0; } } blkN = N; rqB = e.beat + N * e.bpm / 60 / sr; ")
open(p,'w').write(s); print('ok')
