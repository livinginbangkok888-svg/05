# Página FX: los efectos de inserción en 8 módulos (bloques) que se mueven enteros; el orden de la pantalla es el orden del sonido
import sys
p=sys.argv[1]; s=open(p,encoding='utf-8').read()
assert 'fxChainUI' not in s
a="window.__rg = { regrid, applyVis, watchGrids };"; assert s.count(a)==1
s=s.replace(a,"window.__rg = { regrid, applyVis, watchGrids, setP, P };")
for o,n in [("pg.insertBefore(cd, fl.nextSibling)","fl.parentNode.insertBefore(cd, fl.nextSibling)"),("pg.insertBefore(expC, swC.nextSibling)","swC.parentNode.insertBefore(expC, swC.nextSibling)"),("if (eqC) pg.insertBefore(fc, eqC);","if (eqC) eqC.parentNode.insertBefore(fc, eqC);"),("if (eqC) pg.insertBefore(e8c, eqC);","if (eqC) eqC.parentNode.insertBefore(e8c, eqC);")]:
    assert s.count(o)==1,o; s=s.replace(o,n)
CSS=("\n/* === cadena de efectos por módulos (mismo lenguaje que el resto: líneas finas, sin cajas nuevas) === */\n"
".fxchain{grid-column:1/-1;display:grid;grid-template-columns:subgrid;gap:6px;margin:0}"
".fxctop{grid-column:1/-1;display:flex;align-items:center;gap:8px;flex-wrap:wrap;font-size:10px;line-height:12px;color:var(--dim)}"
".fxctop b{color:var(--ink);font-weight:700}.fxctop .fxst{color:var(--ink)}.fxctop .fxst.cu{color:var(--scLa,#1d5be0)}"
".fxmod{grid-column:1/-1;display:grid;grid-template-columns:subgrid;gap:6px}"
".fxmod.drag{opacity:.45}.fxmod.over>.fxmh{box-shadow:inset 0 2px 0 var(--live)}"
".fxmh{grid-column:1/-1;display:flex;align-items:center;gap:8px;padding:6px 0 0;border-top:1px solid var(--line);cursor:grab;user-select:none;font-size:10px;line-height:12px}"
".fxmh .cat{display:inline-block;padding:3px 10px;border-radius:2px;color:#fff;font-weight:700;font-size:11px;line-height:14px}.fxmh .sp{flex:1}.fxchain .fxmod>.fxmh{display:flex!important;padding:0 0 4px!important;cursor:default;border-top:0!important;box-shadow:none!important}.fxchain .fxmod{border:1px solid var(--line);border-radius:8px;padding:12px;background:var(--bg)}.fxchain .fxmod>.card{border-radius:6px}.fxchain .fxmod>.fxmh button{height:24px!important;min-width:26px!important;font-size:12px!important}.fxchain .fxmod>.fxmh button:disabled{opacity:.3}.fxchain .fxmod+.fxmod{margin-top:18px}.fxexb{height:20px!important;padding:0 7px!important;font-size:10px!important;margin-left:auto;margin-right:6px}"
".fxmh .ti{font-weight:700;color:var(--ink)}.fxmh .fx{color:var(--dim);flex:1;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}"
".fxmh .hd{color:var(--dim);letter-spacing:-2px}"
".fxmh button{min-width:22px;height:18px;padding:0 5px;font-size:10px}"
".fxmod>.card{margin:0!important}\n")
JS=r'''
/* ===== FX por categorías: cada categoría es un bloque que se mueve entero (↑ ↓) y su posición es la de la señal; "Exclude" saca un efecto a su propio bloque ===== */
(() => { const CATS = [
    { n: 'EQ · Filter', c: '#0b8a8f', u: [12, 13, 0, 14], t: ['Filter · per drum', 'EQ Eight · per drum', 'EQ', 'Low cut', 'Master EQ · drums', 'Master tone'] },
    { n: 'Distortion', c: '#d7263d', u: [1, 5, 16], t: ['DSP chain', 'Distortion', 'Lo-fi', 'Note crush'] },
    { n: 'Modulation', c: '#ee7a00', u: [6, 9, 2, 3, 8], t: ['Hyper', 'Formant', 'Phaser', 'Flanger', 'Flanger · Phaser · Chorus', 'Ensemble'] },
    { n: 'Texture', c: '#8a6a4f', u: [11, 15], t: ['Blur', 'Hiss', 'Track FX'] },
    { n: 'Stereo', c: '#7b2cbf', u: [4, 10, 7], t: ['Stereo width', 'Binaural', 'Stereo expander'] },
    { n: 'Dynamics', c: '#c2185b', u: [17, 18], t: ['Gater', 'OTT', 'Dynamix compressor'] },
    { n: 'Space', c: '#1e9e57', u: [], fx: 1, t: ['Delay', 'Delay 2', 'Reverb', 'Stretch verb', 'Pitch delay', 'Note reverb', 'Note delay', 'Rhythm Echo', 'Gate Box reverb'] },
    { n: 'Output', c: '#5f6670', u: [], fx: 1, t: ['Crystal vocoder', 'Outputs', 'Output spectrum'] }];
  const UNIT = { 'Filter · per drum': 13, 'EQ Eight · per drum': 12, 'EQ': 0, 'Low cut': 14, 'DSP chain': 1, 'Distortion': 5, 'Lo-fi': 16, 'Hyper': 6, 'Formant': 9, 'Phaser': 2, 'Flanger': 2, 'Flanger · Phaser · Chorus': 3, 'Ensemble': 8, 'Blur': 11, 'Hiss': 15, 'Stereo width': 4, 'Binaural': 10, 'Stereo expander': 7, 'Gater': 17, 'OTT': 18 };
  const UN = { 13: 'Filter per drum', 12: 'EQ Eight', 0: 'EQ', 14: 'Low cut', 1: 'DSP chain', 5: 'Distortion', 16: 'Lo-fi', 6: 'Hyper', 9: 'Formant', 2: 'Phaser · Flanger', 3: 'Drum modulation', 8: 'Ensemble', 11: 'Blur', 15: 'Hiss', 4: 'Stereo width', 10: 'Binaural', 7: 'Stereo expander', 17: 'Gater', 18: 'OTT' };
  const mk = (t, c, x) => { const e = document.createElement(t); if (c) e.className = c; if (x != null) e.textContent = x; return e; };
  const G = () => window.__rg, P = () => G().P, catU = u => CATS.findIndex(c => c.u.includes(u));
  const key = t => { for (const c of CATS) for (const n of c.t) if (t === n || t.startsWith(n + ' ·') || (n.length > 6 && t.startsWith(n))) return n; return null; };
  const unitOf = t => { const k = key(t); return k != null && k in UNIT ? UNIT[k] : -1; };
  const DEF = CATS.flatMap(c => c.u);
  const state = () => { const p = P(); let perm = DEF, ex = 0; if (p.fxord_on >= 2) { const a = []; for (let q = 1; q <= 19; q++) a.push(Math.round(p['fxu' + q])); if (a.slice().sort((x, y) => x - y).every((v, i) => v === i)) { perm = a; ex = (p.fxex | 0) & 524287; } } return { perm, ex, on: p.fxord_on >= 2 }; };
  const blocksOf = (perm, ex) => { const B = [], seen = new Set(); for (const u of perm) { if ((ex >> u) & 1) B.push({ x: u }); else { const c = catU(u); if (c >= 0 && !seen.has(c)) { seen.add(c); B.push({ c }); } } } CATS.forEach((c, i) => { if (!c.fx && !seen.has(i)) B.push({ c: i }); }); return B; };
  const commit = (B, ex) => { const g = G(), perm = B.flatMap(b => b.x !== undefined ? [b.x] : CATS[b.c].u.filter(u => !((ex >> u) & 1))); if (perm.length !== 19) return; perm.forEach((u, q) => g.setP('fxu' + (q + 1), u)); g.setP('fxex', ex); g.setP('fxord_on', 2); layout(true); };
  const move = (i, d) => { const { perm, ex } = state(), B = blocksOf(perm, ex), j = i + d; if (j < 0 || j >= B.length) return; [B[i], B[j]] = [B[j], B[i]]; commit(B, ex); };
  const excl = u => { const { perm, ex } = state(); if ((ex >> u) & 1) { commit(blocksOf(perm, ex).filter(b => b.x !== u), ex & ~(1 << u)); return; } const B = blocksOf(perm, ex), c = catU(u), out = []; for (const b of B) { out.push(b); if (b.c === c) out.push({ x: u }); } commit(out, ex | (1 << u)); };
  let box = null, pg = null, st = null, sig = '', W = new Map();
  const wrap = (id, label, col, fixed) => { let w = W.get(id); if (!w) { w = mk('div', 'fxmod'); const h = mk('div', 'fxmh'), lb = mk('span', 'cat', label), sp = mk('span', 'sp'), inc = mk('button', 'inc', 'Include'), up = mk('button', 'up', '↑'), dn = mk('button', 'dn', '↓'); lb.style.background = col; up.title = 'Earlier in the signal'; dn.title = 'Later in the signal'; inc.title = 'Put it back in its category'; h.append(lb, sp, inc, up, dn); if (fixed) { up.style.display = dn.style.display = 'none'; } w.appendChild(h); W.set(id, w); } return w; };
  const cards = () => { const m = new Map(); document.querySelectorAll('.card > h3 .t').forEach(t => { const n = t.textContent.trim(), k = key(n); if (!k) return; const c = t.closest('.card'); if (!c || c.closest('.dmenu,.ovl')) return; if (!m.has(n)) m.set(n, c); }); return m; };
  const layout = force => { const { perm, ex, on } = state(), B = blocksOf(perm, ex), all = B.concat(CATS.map((c, i) => c.fx ? { c: i } : null).filter(Boolean)), CM = cards();
    const sg = perm.join(',') + '|' + ex + '|' + CM.size + '|' + (document.body.className || '') + (pg && pg.classList.contains('drmode') ? 'd' : ''); if (!force && sg === sig) return; sig = sg;
    const mov = B.length; all.forEach((b, i) => { const isX = b.x !== undefined, cc = isX ? CATS[catU(b.x)] : CATS[b.c], w = wrap(isX ? 'x' + b.x : 'c' + b.c, isX ? UN[b.x] : cc.n, cc.c, !!cc.fx && !isX); const h = w.firstChild;
      h.querySelector('.inc').style.display = isX ? '' : 'none'; h.querySelector('.inc').onclick = e => { e.stopPropagation(); excl(b.x); };
      const up = h.querySelector('.up'), dn = h.querySelector('.dn'); up.disabled = i === 0; dn.disabled = i >= mov - 1; up.onclick = e => { e.stopPropagation(); move(i, -1); }; dn.onclick = e => { e.stopPropagation(); move(i, 1); };
      const want = []; if (isX) { for (const [n, c] of CM) if (unitOf(n) === b.x) want.push(c); } else for (const n of cc.t) for (const [tn, c] of CM) if (key(tn) === n && !(unitOf(tn) >= 0 && (ex >> unitOf(tn)) & 1)) want.push(c);
      want.forEach(c => { if (c.parentElement !== w) w.appendChild(c); }); box.appendChild(w); });
    W.forEach((w, id) => { if (!all.some(b => (b.x !== undefined ? 'x' + b.x : 'c' + b.c) === id)) w.remove(); });
    for (const [n, c] of CM) { const u = unitOf(n), h = c.querySelector(':scope>h3'); if (!h) continue; let xb = h.querySelector('.fxexb'); if (u < 0) { if (xb) xb.remove(); continue; } if (!xb) { xb = mk('button', 'fxexb', 'Exclude'); xb.title = 'Take this effect out of its category so you can move it on its own'; xb.onclick = e => { e.stopPropagation(); excl(unitOf(c.querySelector('h3 .t').textContent.trim())); }; const tg = h.querySelector('.tg'); tg ? h.insertBefore(xb, tg) : h.appendChild(xb); } xb.textContent = (ex >> u) & 1 ? 'Include' : 'Exclude'; }
    W.forEach(w => { w.style.display = [...w.querySelectorAll(':scope>.card')].some(c => getComputedStyle(c).display !== 'none') ? '' : 'none'; });
    st.textContent = on ? 'Custom order' : 'Default order'; box.querySelector('.rst').style.display = on ? '' : 'none'; const g = G(); if (g) requestAnimationFrame(g.regrid); };
  const build = () => { if (box) return true; const all = [...document.querySelectorAll('.card h3 .t')], hy = all.find(x => x.textContent.trim() === 'Hyper'); if (!hy) return false; pg = hy.closest('.card').parentElement;
    box = mk('div', 'fxchain'); const top = mk('div', 'fxctop'); top.append(mk('b', '', 'Signal chain'), st = mk('span', 'fxst')); const rst = mk('button', 'rst', 'Default order'); rst.onclick = () => { const g = G(); g.setP('fxex', 0); g.setP('fxord_on', 0); layout(true); }; top.appendChild(rst); box.appendChild(top);
    const sd = [...pg.children].filter(x => x.classList.contains('sectd')); pg.insertBefore(box, sd[0] ? sd[0].nextSibling : pg.firstChild); sd.slice(1).forEach(x => x.style.display = 'none');
    layout(true); const g = G(); if (g) g.watchGrids(); return true; };
  const tick = () => { try { if (G() && build()) layout(false); } catch (e) { console.warn('fxChainUI', e); } };
  window.fxChainUI = tick; setInterval(tick, 400); setTimeout(tick, 0); addEventListener('click', () => setTimeout(tick, 30), true); })();
'''
i=s.index('</style>'); s=s[:i]+CSS+s[i:]
j=s.rindex('</script>'); s=s[:j]+JS+s[j:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
