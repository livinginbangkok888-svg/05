# orden por EFECTO (unidad): fxord_on 2 = fxu1..fxu19 es la permutación de las 19 unidades del rack; fxex = efectos sacados de su categoría (solo interfaz)
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n):
    global s
    assert s.count(o)==1,(s.count(o),o[:80]); s=s.replace(o,n)
rep("PD.push(['fxord_on', 'FX ORDER ON', 0, 1, 0, 'l', '', 'FX ORDER']); for (let q = 1; q <= 8; q++) PD.push(['fxo' + q, 'FX ORDER ' + q, 0, 7, q - 1, 'l', '', 'FX ORDER']);",
    "PD.push(['fxord_on', 'FX ORDER ON', 0, 2, 0, 'l', '', 'FX ORDER']); for (let q = 1; q <= 8; q++) PD.push(['fxo' + q, 'FX ORDER ' + q, 0, 7, q - 1, 'l', '', 'FX ORDER']); for (let q = 1; q <= 19; q++) PD.push(['fxu' + q, 'FX UNIT ' + q, 0, 18, q - 1, 'l', '', 'FX ORDER']); PD.push(['fxex', 'FX EXCLUDED', 0, 524287, 0, 'i', '', 'FX ORDER']);")
rep("  fxOrd() { const P = this.P, U = this.fxU || (this.fxU = new Int32Array(19)); let ok = P[I.fxord_on] >= 1;",
    "  fxOrd() { const P = this.P, U = this.fxU || (this.fxU = new Int32Array(19)); if (P[I.fxord_on] >= 2) { let seen = 0, ok2 = true; for (let q = 0; q < 19; q++) { const v = Math.round(P[I.fxu1 + q]); if (!(v >= 0 && v < 19) || (seen >> v) & 1) { ok2 = false; break; } seen |= 1 << v; } if (ok2) { for (let q = 0; q < 19; q++) U[q] = Math.round(P[I.fxu1 + q]); this.ordOn = 1; return; } } let ok = P[I.fxord_on] >= 1;")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
