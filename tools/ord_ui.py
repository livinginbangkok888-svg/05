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
".fxmh .n{color:var(--dim);font-weight:700;font-variant-numeric:tabular-nums;min-width:12px}"
".fxmh .ti{font-weight:700;color:var(--ink)}.fxmh .fx{color:var(--dim);flex:1;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}"
".fxmh .hd{color:var(--dim);letter-spacing:-2px}"
".fxmh button{min-width:22px;height:18px;padding:0 5px;font-size:10px}"
".fxmod>.card{margin:0!important}\n")
JS=r'''
/* ===== FX: cadena de inserción en módulos. Arrastra un módulo (o usa ↑ ↓) para cambiar el orden en el que suena ===== */
(() => { const MODS = [['Hyper', ['Hyper']], ['Drive · Lo-fi', ['Distortion', 'Lo-fi', 'Note crush']], ['Tone · EQ & filters', ['EQ', 'Low cut', 'Formant']], ['DSP chain', ['DSP chain']], ['Modulation', ['Phaser', 'Flanger', 'Ensemble', 'Gater']], ['Stereo · Pan', ['Stereo width']], ['Space · Texture', ['Blur', 'Hiss']], ['Dynamics', ['OTT']]];
  const mk = (t, c, x) => { const e = document.createElement(t); if (c) e.className = c; if (x != null) e.textContent = x; return e; };
  let box = null, mods = [], st = null, sig = '';
  const G = () => window.__rg, P = () => G().P;
  const order = () => { const p = P(); if (!(p.fxord_on >= 1)) return [0, 1, 2, 3, 4, 5, 6, 7]; const o = []; for (let q = 1; q <= 8; q++) o.push(Math.round(p['fxo' + q])); return o.slice().sort().every((v, i) => v === i) ? o : [0, 1, 2, 3, 4, 5, 6, 7]; };
  const commit = o => { const g = G(); o.forEach((v, q) => g.setP('fxo' + (q + 1), v)); g.setP('fxord_on', 1); layout(true); };
  const move = (m, to) => { const o = order(), i = o.indexOf(m); if (i < 0 || to < 0 || to > 7 || to === i) return; o.splice(i, 1); o.splice(to, 0, m); commit(o); };
  const layout = force => { const o = order(), on = P().fxord_on >= 1, sg = o.join('') + (on ? 1 : 0); if (!force && sg === sig) return; sig = sg;
    o.forEach((m, i) => { const w = mods[m]; w.querySelector('.n').textContent = String(i + 1).padStart(2, '0'); { const c0 = w.querySelector(':scope>.card:not([style*="display: none"])') || w.querySelector(':scope>.card'), h = c0 && c0.querySelector(':scope>h3'); w.querySelectorAll('.fxn,.fxud').forEach(x => { if (!h || !h.contains(x)) x.remove(); }); if (h) { let nb = h.querySelector('.fxn'); if (!nb) { nb = mk('span', 'fxn'); h.insertBefore(nb, h.firstChild); nb.addEventListener('pointerdown', e => w.querySelector('.fxmh').dispatchEvent(new PointerEvent('pointerdown', e))); const u = mk('button', 'fxud', '↑'), d = mk('button', 'fxud', '↓'); u.title = 'Earlier in the chain'; d.title = 'Later in the chain'; u.onclick = e => { e.stopPropagation(); move(m, order().indexOf(m) - 1); }; d.onclick = e => { e.stopPropagation(); move(m, order().indexOf(m) + 1); }; const t = h.querySelector('.t'); (t && t.nextSibling) ? h.insertBefore(d, t.nextSibling) : h.appendChild(d); h.insertBefore(u, d); } nb.textContent = String(i + 1).padStart(2, '0'); const bs = h.querySelectorAll('.fxud'); bs[0].disabled = i === 0; bs[1].disabled = i === 7; } } w.querySelector('.up').disabled = i === 0; w.querySelector('.dn').disabled = i === 7; box.appendChild(w); });
    st.textContent = on ? 'Custom order' : 'Classic order';
    st.classList.toggle('cu', on); box.querySelector('.rst').style.display = on ? '' : 'none'; };
  const build = () => { if (box) return true; const all = [...document.querySelectorAll('.card h3 .t')], find = t => { const h = all.find(x => x.textContent.trim() === t); return h && h.closest('.card'); };
    const hy = find('Hyper'), ott = find('OTT'); if (!hy || !ott || hy.parentElement !== ott.parentElement) return false; const pg = hy.parentElement;
    box = mk('div', 'fxchain'); const top = mk('div', 'fxctop'); top.append(mk('b', '', 'Signal chain'), st = mk('span', 'fxst')); const rst = mk('button', 'rst', 'Classic order'); rst.title = 'Back to the order of earlier versions (presets made before sound exactly as they did)'; rst.onclick = () => { G().setP('fxord_on', 0); layout(true); }; top.appendChild(rst); box.appendChild(top);
    MODS.forEach(([title, cards], m) => { const w = mk('div', 'fxmod'), h = mk('div', 'fxmh'); h.title = 'Drag to move the whole module';
      const up = mk('button', 'up', '↑'), dn = mk('button', 'dn', '↓'); up.title = 'Earlier in the chain'; dn.title = 'Later in the chain'; up.onclick = e => { e.stopPropagation(); move(m, order().indexOf(m) - 1); }; dn.onclick = e => { e.stopPropagation(); move(m, order().indexOf(m) + 1); };
      h.append(mk('span', 'hd', '⋮⋮'), mk('span', 'n', ''), mk('span', 'ti', title), mk('span', 'fx', cards.length > 1 || cards[0] !== title ? cards.join(' · ') : ''), up, dn); w.appendChild(h);
      for (const c of cards.map(find).filter(Boolean)) { if (c.querySelector('h3 .t').textContent.trim() === 'Note crush') c.classList.add('syonly'); w.appendChild(c); }
      h.addEventListener('pointerdown', e => { if (e.button !== 0 || e.target.closest('button')) return; const x0 = e.clientX, y0 = e.clientY; let on = false, tgt = -1;
        const sc = (n => { while (n && n !== document.body) { const o = getComputedStyle(n).overflowY; if ((o === 'auto' || o === 'scroll') && n.scrollHeight > n.clientHeight) return n; n = n.parentElement; } return document.scrollingElement; })(box);
        const mv = ev => { const R = sc === document.scrollingElement ? { top: 0, bottom: innerHeight } : sc.getBoundingClientRect(); if (ev.clientY < R.top + 50) sc.scrollTop -= 24; else if (ev.clientY > R.bottom - 50) sc.scrollTop += 24; if (!on && Math.hypot(ev.clientX - x0, ev.clientY - y0) < 6) return; if (!on) { on = true; w.classList.add('drag'); document.body.style.cursor = 'grabbing'; }
          const u = document.elementFromPoint(ev.clientX, ev.clientY), t = u && u.closest('.fxmod'); tgt = t ? mods.indexOf(t) : -1; mods.forEach(x => x.classList.toggle('over', x === t && t !== w)); };
        const upf = () => { removeEventListener('pointermove', mv); removeEventListener('pointerup', upf); document.body.style.cursor = ''; w.classList.remove('drag'); mods.forEach(x => x.classList.remove('over')); if (on && tgt >= 0 && tgt !== m) move(m, order().indexOf(tgt)); };
        addEventListener('pointermove', mv); addEventListener('pointerup', upf); });
      mods.push(w); });
    const sd = [...pg.children].find(x => x.classList.contains('sectd')); pg.insertBefore(box, sd ? sd.nextSibling : hy);
    layout(true); const g = G(); if (g) { g.watchGrids(); requestAnimationFrame(g.regrid); } return true; };
  const tick = () => { try { if (G() && build()) layout(false); } catch (e) { console.warn('fxChainUI', e); } };
  window.fxChainUI = tick; setInterval(tick, 400); setTimeout(tick, 0); })();
'''
i=s.index('</style>'); s=s[:i]+CSS+s[i:]
j=s.rindex('</script>'); s=s[:j]+JS+s[j:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
