# Visor de wavetable como Serum: Stack · 2D · 3D (girando) · Unison (las voces desafinadas moviéndose)
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n):
    global s
    assert s.count(o)==1,(s.count(o),o[:80]); s=s.replace(o,n)
rep("const curF = Math.round(cur * (nf - 1)); g.lineJoin = 'round';",
    "const curF = Math.round(cur * (nf - 1)); g.lineJoin = 'round'; { const vm = (window.__wtv || [])[s] | 0; if (vm) { wtView(s, vm, g, w, h, d, wc, cur); return; } }")
rep("left.append(c, ts, wb);",
    "{ const vb = el('div', 'wtvm'); [[1, '2D'], [0, '3D']].forEach(([k, n]) => { const b = el('button', '', n); b.onclick = () => { (window.__wtv || (window.__wtv = []))[s] = k; vb.querySelectorAll('button').forEach(x => x.classList.toggle('on', x === b)); drawWT(s); }; if (k === 1) b.classList.add('on'); vb.appendChild(b); }); (window.__wtv || (window.__wtv = []))[s] = 1; left.append(vb); } left.append(c, ts, wb);")
JS=r"""
function wtFrame(wc, f, j, N) { return wc.fr[f * 2048 + ((j % N) + N) % N * 2048 / N | 0]; }
function wtView(s, vm, g, w, h, d, wc, cur) { const nf = wc.nf, curF = Math.round(cur * (nf - 1)), t = performance.now() / 1000, N = 128;
  g.lineJoin = 'round'; g.lineCap = 'round';
  if (vm === 1) { /* 2D: el fotograma actual grande, relleno suave como Serum */ const mid = h / 2, A = h * 0.42; g.strokeStyle = C.line; g.lineWidth = d; g.beginPath(); g.moveTo(0, mid); g.lineTo(w, mid); g.stroke();
    g.beginPath(); for (let j = 0; j <= N; j++) { const x = j / N * w, y = mid - wtFrame(wc, curF, j, N) * A; j ? g.lineTo(x, y) : g.moveTo(x, y); } const path = new Path2D(); g.lineTo(w, mid); g.lineTo(0, mid); g.closePath(); g.globalAlpha = 0.16; g.fillStyle = C.live; g.fill(); g.globalAlpha = 1;
    g.beginPath(); for (let j = 0; j <= N; j++) { const x = j / N * w, y = mid - wtFrame(wc, curF, j, N) * A; j ? g.lineTo(x, y) : g.moveTo(x, y); } g.strokeStyle = C.live; g.lineWidth = 2 * d; g.stroke();
    g.fillStyle = C.dim; g.font = 9 * d + 'px Helvetica, Arial'; g.fillText('Frame ' + (curF + 1) + ' / ' + nf, 4 * d, h - 4 * d); return; }
  if (vm === 2) { /* 3D fijo como Serum: todos los fotogramas en profundidad, con las líneas ocultas tapadas */ const show = Math.min(nf, 64), yaw = 0.62, pitch = 0.55, cy = Math.cos(yaw), sy = Math.sin(yaw), cp = Math.cos(pitch), sp = Math.sin(pitch), sc = Math.min(w * 0.36, h * 0.62), P3 = (x, y, z) => { const X = x * cy - z * sy, Z = x * sy + z * cy, Y = y * cp - Z * sp, Z2 = y * sp + Z * cp, k = 2.6 / (2.6 + Z2); return [w / 2 + X * sc * k, h * 0.52 - Y * sc * k]; };
    for (let k = show - 1; k >= 0; k--) { const f = show > 1 ? Math.round(k / (show - 1) * (nf - 1)) : 0, isC = nf > 1 ? Math.abs(f - curF) <= Math.max(0.5, (nf - 1) / (show - 1) / 2) : true, z = ((show > 1 ? k / (show - 1) : 0.5) * 2 - 1) * 0.9, pts = []; for (let j = 0; j <= 64; j++) pts.push(P3(j / 64 * 2 - 1, wtFrame(wc, f, j * 2, N) * 0.45, z));
      const b0 = P3(1, -0.55, z), b1 = P3(-1, -0.55, z); g.beginPath(); pts.forEach(([x, y], j) => j ? g.lineTo(x, y) : g.moveTo(x, y)); g.lineTo(b0[0], b0[1]); g.lineTo(b1[0], b1[1]); g.closePath(); g.fillStyle = C.bg; g.fill();
      g.beginPath(); pts.forEach(([x, y], j) => j ? g.lineTo(x, y) : g.moveTo(x, y)); g.strokeStyle = isC ? C.live : C.dim; g.globalAlpha = isC ? 1 : 0.75; g.lineWidth = (isC ? 2 : 0.8) * d; g.stroke(); g.globalAlpha = 1; }
    return; }
}
function wtAnim() { return; let wtAnT = 0; if (wtAnT) return; const tick = () => { wtAnT = 0; const V = window.__wtv || []; let any = 0; for (let s = 0; s < 2; s++) if ((V[s] === 2 || V[s] === 3) && wtCv[s] && wtCv[s].offsetParent) { drawWT(s); any = 1; } if (any || V.some(v => v === 2 || v === 3)) wtAnT = setTimeout(() => requestAnimationFrame(tick), any ? 33 : 400); }; wtAnT = setTimeout(() => requestAnimationFrame(tick), 30); }
"""
rep("function oscCard(s) {", JS + "function oscCard(s) {")
CSS="<style>.wtvm{display:flex;gap:2px;margin-bottom:4px}.wtvm button{flex:1;height:18px!important;padding:0 4px!important;font-size:9.5px!important}.wtvm button.on{background:var(--ink)!important;color:var(--bg)!important;border-color:var(--ink)!important}</style>"
i=s.index('</head>'); s=s[:i]+CSS+s[i:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
