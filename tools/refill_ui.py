# Secuenciador: tiempos 2 y 4 en gris claro · LIVE: columna Refill con micro-botones 2/4/8/16 y rampas ↑↓ · mezclador: punto azul al sonar cada pista
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n):
    global s
    assert s.count(o)==1,(s.count(o),o[:80]); s=s.replace(o,n)
rep("DLK = ['add', 'chaos', 'ghost', 'roll', 'hum', 'pp', 'rpan', 'rcut', 'rpit', 'rdec']","DLK = ['add', 'chaos', 'ghost', 'roll', 'hum', 'pp', 'rpan', 'rcut', 'rpit', 'rdec', 'rfl']")
rep("['roll', 'Rolls', 'Turns hits into rolls (+) or rolls into single hits (−)'], ", "['roll', 'Rolls', 'Turns hits into rolls (+) or rolls into single hits (−)'], ['rfl', 'Refill', 'In the last quarter of every bar, any active hit can become a roll: only on that hit, or from that hit to the end of the bar. The higher, the more often. Pick the roll lengths (2 · 4 · 8 · 16 hits) and the volume ramps (↑ ↓). Does nothing on tracks that already have a programmed roll or bouncing'], ")
rep("lg.appendChild(el('span', '', '')); for (const [, n, tip] of LCOL) { const h = el('span', 'drlh', n); h.title = tip; lg.appendChild(h); }",
    "lg.appendChild(el('span', '', '')); const drRflMini = () => { const w = el('span', 'rflm'), B = []; [[0, '2'], [1, '4'], [2, '8'], [3, '16']].forEach(([i, tx]) => { const b = el('button', '', tx); b.title = 'Rolls of ' + tx + ' hits'; b.onclick = e => { e.stopPropagation(); setP('dl_rfll', (P.dl_rfll | 0) ^ (1 << i)); ref(); }; B.push([b, 'dl_rfll', i]); w.appendChild(b); }); [[0, '↑', 'Volume ramp up'], [1, '↓', 'Volume ramp down']].forEach(([i, tx, tt]) => { const b = el('button', '', tx); b.title = tt + ' (both on = random)'; b.onclick = e => { e.stopPropagation(); setP('dl_rflr', (P.dl_rflr | 0) ^ (1 << i)); ref(); }; B.push([b, 'dl_rflr', i]); w.appendChild(b); }); const ref = () => B.forEach(([b, id, i]) => b.classList.toggle('on', !!(((P[id] | 0) >> i) & 1))); ref(); seqRefs.push(ref); setInterval(() => { if (w.offsetParent) ref(); }, 700); return w; };\n  for (const [k_, n, tip] of LCOL) { const h = el('span', 'drlh', n); h.title = tip; if (k_ === 'rfl') { h.classList.add('rflh'); h.appendChild(drRflMini()); } lg.appendChild(h); }")
rep("sp.append(nm, lv, pn, bt); mxw.appendChild(sp); MXS.push({ nm, lv, pn, mB, sB }); }",
    "const dot = el('span', 'drdot'); dot.title = 'Lights up when this track plays'; sp.append(dot, nm, lv, pn, bt); mxw.appendChild(sp); MXS.push({ nm, lv, pn, mB, sB, dot }); }\n  { const lit = new Float64Array(8), pv = new Float64Array(8); let sig = ''; const loop = () => { requestAnimationFrame(loop); if (!MXS[0] || !MXS[0].dot.offsetParent) return; const now = performance.now(), M = window.__MTR;\n      if (M) for (let t = 0; t < 8; t++) { const r = M[11 + t] || 0; if (r > 0.004 && r > pv[t] * 1.35) lit[t] = now; pv[t] = r; }\n      const nc = document.querySelectorAll('#drp .gdc.now'); let sg = ''; nc.forEach(c => { sg += c.getAttribute('aria-label') + ';'; }); if (sg !== sig) { sig = sg; nc.forEach(c => { if (!c.classList.contains('hit')) return; const m = /track (\\d+)/.exec(c.getAttribute('aria-label') || ''); if (m) lit[(+m[1]) - 1] = now; }); }\n      MXS.forEach((x, t) => x.dot.classList.toggle('on', now - lit[t] < 120)); }; requestAnimationFrame(loop); }")
CSS="""<style>
#drp .gdcells>button.gdc:nth-of-type(8n+5),#drp .gdcells>button.gdc:nth-of-type(8n+6),#drp .gdcells>button.gdc:nth-of-type(8n+7),#drp .gdcells>button.gdc:nth-of-type(8n+8){background-color:#eeeeee!important}
html[data-theme=dark] #drp .gdcells>button.gdc:nth-of-type(8n+5),html[data-theme=dark] #drp .gdcells>button.gdc:nth-of-type(8n+6),html[data-theme=dark] #drp .gdcells>button.gdc:nth-of-type(8n+7),html[data-theme=dark] #drp .gdcells>button.gdc:nth-of-type(8n+8){background-color:#1b1b1b!important}
.drlg{grid-template-columns:150px repeat(11,minmax(46px,1fr))!important}
.drlh.rflh{display:flex;flex-direction:column;align-items:center;gap:3px}
.rflm{display:flex;gap:2px;justify-content:center;flex-wrap:nowrap}
.rflm button{height:15px!important;min-width:0!important;padding:0 3px!important;font-size:8.5px!important;line-height:13px!important;border-radius:2px}
.rflm button.on{background:var(--ink)!important;color:var(--bg)!important;border-color:var(--ink)!important}
.drdot{display:inline-block;flex:0 0 auto;width:9px;height:9px;border-radius:50%;background:var(--line);margin-right:6px;align-self:center;transition:background .06s}
.drdot.on{background:#1d6bff;box-shadow:0 0 6px #1d6bff}
</style>"""
i=s.index('</head>'); s=s[:i]+CSS+s[i:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
