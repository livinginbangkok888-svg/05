# Rnd cutoff (LIVE) por nota también en rolls y bouncing: el corte de la pista se fija cuando el golpe empieza a sonar, no al programarlo
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n,c=1):
    global s
    k=s.count(o); assert k==c,(k,o[:90]); s=s.replace(o,n)
rep("this.lvPan = 0; if (t < 8 && !this.lv2a) e.rcF[t] = 1;","this.lvPan = 0; this.eRc = e.rcF; let rcv = t < 8 ? 1 : 0;")
rep("e.rcF[t] = rc > 0 ? Math.pow(2, -h(1) * rc * 7.5) : 1;","if (t < 8) rcv = rc > 0 ? Math.pow(2, -h(1) * rc * 7.5) : 1;")
rep("e.dsHit(t, o, vel); if ((this.dk[t * GDKN] | 0) === 46) { if (!this.xtq)","e.dsHit(t, o, vel); if ((this.dk[t * GDKN] | 0) === 46) { if (rcv > 0) e.rcF[t] = rcv; if (!this.xtq)")
rep("p.st = 0; p.fo = 1; p.cut = cut;","p.st = 0; p.fo = 1; p.cut = cut; p.rcf = rcv;")
rep("if (!p.st) { p.st = 1; if (this.rcut && p.q0)","if (!p.st) { p.st = 1; if (p.rcf > 0 && this.eRc) this.eRc[p.trk] = p.rcf; if (this.rcut && p.q0)")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
