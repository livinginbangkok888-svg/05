# roll: la forma de velocidad puede mover el filtro (vt 0 velocidad, 1 filtro, 2 los dos; vi 1 = invertido: más velocidad, más cerrado)
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n):
    global s
    assert s.count(o)==1,(s.count(o),o[:80]); s=s.replace(o,n)
rep("const GDKN = GDKP.length, GDSF = 27,","const GDKN = GDKP.length, GDSF = 29,")
rep("const pc = A[o0 + 21], vw = A[o0 + 22] | 0,","const pc = A[o0 + 21], vt = A[o0 + 27] | 0, vi = A[o0 + 28] | 0, vw = A[o0 + 22] | 0,")
rep("this.dfire(e, tt, o + Math.round(H[q] * sps), vel * g, ","this.dfire(e, tt, o + Math.round(H[q] * sps), vel * (vt === 1 ? 1 : g), ")
rep("fr ? Math.pow(2, -fr * 4 * u) : 1, sv, so, q === Q - 1 ? th : 0); } } } }","(fr ? Math.pow(2, -fr * 4 * u) : 1) * (vt ? Math.pow(2, (vi ? -Math.min(1, g) : Math.min(1, g) - 1) * 6) : 1), sv, so, q === Q - 1 ? th : 0); } } } }")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
