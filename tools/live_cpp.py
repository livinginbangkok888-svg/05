import sys
p='/home/claude/vst/N00000-V59/plugin/Source/engine/GGlitch.h'; s=open(p).read()
def rep(o,n):
    global s
    assert s.count(o)==1,(s.count(o),o[:80]); s=s.replace(o,n)
rep("double cut = 0, gid = 0, q0 = 0,","double cut = 0, rcf = 0, gid = 0, q0 = 0,")
rep("double dvL = 0, dvR = 0, ddL = 0, ddR = 0, hT[160] {};","double dvL = 0, dvR = 0, ddL = 0, ddR = 0, hT[160] {}; double* eRc = nullptr;")
rep("lvPan = 0; if (t < 8 && ! lv2a) e.rcF[t] = 1;","lvPan = 0; eRc = e.rcF.data(); double rcv = t < 8 ? 1 : 0;")
rep("e.rcF[t] = rc > 0 ? std::pow (2.0, -h (1) * rc * 7.5) : 1;","if (t < 8) rcv = rc > 0 ? std::pow (2.0, -h (1) * rc * 7.5) : 1;")
rep("if (toI32 (dk[(size_t) (t * GDKN)]) == 46) { hasXtq = true;","if (toI32 (dk[(size_t) (t * GDKN)]) == 46) { if (rcv > 0) e.rcF[(size_t) t] = rcv; hasXtq = true;")
rep("p.cOn = 0; p.cW = 0; p.trk = t; p.ck = toI32 (K[(size_t) (b + 21)]); p.st = 0; p.fo = 1; p.cut = cut;","p.cOn = 0; p.cW = 0; p.trk = t; p.ck = toI32 (K[(size_t) (b + 21)]); p.st = 0; p.fo = 1; p.cut = cut; p.rcf = rcv;")
rep("if (! q.st) { q.st = 1; if (rcut && q.q0 != 0)","if (! q.st) { q.st = 1; if (q.rcf > 0 && eRc != nullptr) eRc[q.trk] = q.rcf; if (rcut && q.q0 != 0)")
open(p,'w').write(s); print('ok')
