# golpes de roll/bouncing lejanos: se reservan en cola y se disparan cuando llega su bloque (no agotan las 32 voces de golpe)
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n,c=1):
    global s
    k=s.count(o); assert k==c,(k,o[:90]); s=s.replace(o,n)
rep("  dfire(e, t, o, vel, pit, dm = 1, cut = 0, fm = 1, sv = 0, so = 0, th = 0) { ",
    "  dfire(e, t, o, vel, pit, dm = 1, cut = 0, fm = 1, sv = 0, so = 0, th = 0) { if (this.blkN > 0 && o >= this.blkN) { const Q_ = this.dq || (this.dq = []); if (Q_.length < 512) Q_.push([t, o, vel, pit, dm, cut, fm, sv, so, th, this.cgid, this.cq0]); return; } ")
rep("  dblock(e, N) { ",
    "  dblock(e, N) { { const Q_ = this.dq; if (Q_ && Q_.length) { if (Math.abs(e.beat - (this.rqB || 0)) > 1e-6) Q_.length = 0; else { const pn = this.blkN, g0 = this.cgid, c0 = this.cq0; this.blkN = N; let w = 0; for (let i = 0; i < Q_.length; i++) { const a = Q_[i]; a[1] -= pn; if (a[1] < N) { this.cgid = a[10]; this.cq0 = a[11]; this.dfire(e, a[0], Math.max(0, a[1]), a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]); } else Q_[w++] = a; } Q_.length = w; this.cgid = g0; this.cq0 = c0; } } this.blkN = N; this.rqB = e.beat + N * e.bpm / 60 / this.sr; } ")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
