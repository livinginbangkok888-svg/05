# Secuenciador de batería: rolls con forma de velocidad (olas), curva de pitch y bouncing fuera de la grid (motor JS)
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n,c=1):
    global s
    k=s.count(o); assert k==c,(k,o[:90]); s=s.replace(o,n)
rep("const GDKN = GDKP.length, GDSF = 21,","const GDKN = GDKP.length, GDSF = 27,")
# forma de velocidad: 0 off · 1 sine · 2 Λ · 3 square · 4 saw ↓ · 5 saw ↑ · 6 V · 7 exp in · 8 exp out · 9 cubic S · 10 steps · 11 random · 12 drop · 13 bell
rep("function MGFactory() {\n'use strict';","function MGFactory() {\n'use strict';\nconst GDVWL = [0, -2, -3, -4, 4, 2, 8, 16];\nfunction gdWave(k, p, q) { p = p - Math.floor(p); switch (k) { case 1: return 0.5 - 0.5 * Math.cos(2 * Math.PI * p); case 2: return 1 - Math.abs(2 * p - 1); case 3: return p < 0.5 ? 1 : 0; case 4: return 1 - p; case 5: return p; case 6: return Math.abs(2 * p - 1); case 7: return 1 - Math.pow(p, 4); case 8: return Math.pow(1 - p, 4); case 9: return 1 - p * p * (3 - 2 * p); case 10: return Math.round(Math.abs(2 * p - 1) * 5) / 5; case 11: { const h = Math.sin((q + 1) * 12.9898) * 43758.5453; return h - Math.floor(h); } case 12: return p < 0.9 ? 1 : 0.1; case 13: return Math.pow(Math.sin(Math.PI * p), 3); default: return 1; } }")
o="        const v0 = rv > 0 ? 1 - rv : 1, v1 = rv < 0 ? 1 + rv : 1,"
n="""        const bm = A[o0 + 25] | 0; if (bm > 0) { const nb = clamp(A[o0 + 26] | 0, 2, 64), R = 0.8, D = this.bD || (this.bD = new Float64Array(64)), hh = (nb - 1) / 2; let tot = 0; for (let k = 0; k < nb; k++) { const w = bm === 1 ? Math.pow(R, k) : bm === 2 ? Math.pow(R, nb - 1 - k) : Math.pow(R, hh - Math.abs(k - hh)); D[k] = w; tot += w; } Q = 0; let xb = 0; for (let k = 0; k < nb && Q < 150; k++) { H[Q++] = xb; xb += D[k] / tot * rs; } }
        const pc = A[o0 + 21], vw = A[o0 + 22] | 0, vwl = GDVWL[clamp(A[o0 + 23] | 0, 0, 7)], vwd = A[o0 + 24];
""" + o
rep(o,n)
rep("g = Math.max(0.04, v0 + (v1 - v0) * uu);","g = Math.max(0.04, (v0 + (v1 - v0) * uu) * (vw > 0 && vwd > 0 ? 1 - vwd * (1 - gdWave(vw, vwl > 0 ? H[q] / vwl : vwl < 0 ? H[q] / Math.max(rs, 1e-9) * -vwl : H[q] / Math.max(rs, 1e-9), q)) : 1));")
rep("pit + rp * q + (ao && odd","pit + (pc !== 0 && Q > 1 ? rp * (Q - 1) * (pc >= 0 ? Math.pow(u, 1 + pc * 3) : 1 - Math.pow(1 - u, 1 - pc * 3)) : rp * q) + (ao && odd")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
