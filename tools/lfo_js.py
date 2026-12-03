# LFO sin destino = apagado: el motor no lo calcula y la UI no lo anima (se ve gris); con destino se ve azul
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n):
    global s
    assert s.count(o)==1,o[:80]; s=s.replace(o,n)
rep("for (let i = 0; i < 4; i++) { const l = this.lfo[i]; let ph;","for (let i = 0; i < 4; i++) { const l = this.lfo[i]; if (!(l.target >= 0 && l.target < NP)) { l.val = 0; l.out = -1e9; continue; } let ph;")
rep("if (VIS_ON && curTab === 'mod') for (let i = 0; i < 4; i++) { const [g, w, h, d] = fit(lfcv[i]),",
    "if (VIS_ON && curTab === 'mod') for (let i = 0; i < 4; i++) { { const on_ = !!X.lf[i].target, bx_ = lfcv[i].parentElement; if (bx_) { bx_.classList.toggle('lfon', on_); bx_.classList.toggle('lfoff', !on_); } if (!on_ && !lfLockMode[i]) { const sg_ = X.lf[i].tab.join() + '|' + X.lf[i].grid + '|' + X.lf[i].glide + '|' + (X.lf[i].lock || []).join() + '|' + lfcv[i].clientWidth; if (lfcv[i]._sg === sg_) continue; lfcv[i]._sg = sg_; } else lfcv[i]._sg = ''; } const [g, w, h, d] = fit(lfcv[i]),")
i=s.index('</style>'); s=s[:i]+".lfo>.hd{padding:4px 6px;border-radius:2px 2px 0 0}.lfo.lfon>.hd{background:var(--live)}.lfo.lfon>.hd b{color:#fff}.lfo.lfoff>:not(.hd){opacity:.42}\n"+s[i:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
