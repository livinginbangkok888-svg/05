# Estilo de mercado: en todo el plugin, cada tarjeta ordena sus secciones igual:
# 1) diseño de sonido (gris claro) · 2) envolvente A-H-D-S-R (gris algo más oscuro) · 3) Output: Mix, Pan, Level (azul)
import sys
p=sys.argv[1]; s=open(p,encoding='utf-8').read()
assert 'secStyle' not in s
CSS=("\n/* === estilo unificado por tipo de sección === */\n"
":root{--scS:#f3f4f6;--scE:#e4e6ea;--scL:#e3edfc;--scLb:#bcd3f7;--scLa:#1d5be0}"
"html[data-theme=dark]{--scS:#151617;--scE:#202226;--scL:#0f1e38;--scLb:#24457d;--scLa:#82a6ff}"
".secs{gap:6px!important}"
".sec.sc-s{background:var(--scS)!important}.sec.sc-e{background:var(--scE)!important}"
".sec.sc-l{background:var(--scL)!important;box-shadow:inset 0 0 0 1px var(--scLb)!important}"
".sec.sc-l>.st{color:var(--scLa)!important;font-weight:700!important}"
".sec.sc-l .kn .va{stroke:var(--scLa)!important}.sec.sc-l .kl,.sec.sc-l .tg b,.sec.sc-l .sl b{color:var(--scLa)!important}"
".sec{border-radius:6px!important}"
".rzc .rzh{font-family:inherit!important;letter-spacing:0!important;font-size:10px!important;font-weight:600!important}"
".rzc>.secs{margin:4px 0 2px!important}\n")
JS=r'''
/* ===== estilo unificado: en cada tarjeta, las secciones en el mismo orden y color por tipo
   diseño de sonido (gris claro) → envolvente Attack·Hold·Decay·Sustain·Release (gris más oscuro) → Output: Mix·Pan·Level (azul) ===== */
(() => { const el = (t, c, x) => { const e = document.createElement(t); if (c) e.className = c; if (x != null) e.textContent = x; return e; }; const lab = e => ((e.classList.contains('kn') ? e.querySelector('.kl') : e.querySelector('b')) || {}).textContent || '';
  const isC = e => e.nodeType === 1 && (e.classList.contains('kn') || e.classList.contains('tg') || e.classList.contains('sl'));
  const ENV = /^(?:amp |env |filter |flt |f\.? )?(attack|atk|att|a|hold|h|decay|dec|d|sustain|sus|s|release|rel|r)$/i, EO = { attack: 0, atk: 0, att: 0, a: 0, hold: 1, h: 1, decay: 2, dec: 2, d: 2, sustain: 3, sus: 3, s: 3, release: 4, rel: 4, r: 4 };
  const LV = /^(mix|wet|dry|dry\/wet|wet\/dry|return|send|level|lvl|volume|vol|out|output|out gain|makeup|gain|[\w.-]+ mix|[\w.-]+ level|[\w.-]+ vol)$/i;
  const envK = e => { const m = isC(e) && e.classList.contains('kn') && lab(e).trim().match(ENV); return m ? EO[m[1].toLowerCase()] : -1; };
  const lvK = e => { if (!isC(e) || !e.classList.contains('kn')) return -1; const t = lab(e).trim(); if (/^out$/i.test(t) && /^Slicing$/.test(((e.closest('.card') || {}).querySelector ? (e.closest('.card').querySelector('h3 .t') || {}).textContent : '') || '')) return -1; if (/^pan$/i.test(t)) return 1; return LV.test(t) ? (/mix|wet|dry|return|send/i.test(t) ? 0 : 2) : -1; };
  const mkSec = (title, cls) => { const s = el('div', 'sec ' + cls), si = el('div', 'si'); s.append(el('div', 'st', title), si); return s; };
  const sortBy = (si, key) => { const ch = [...si.children], o = ch.map((e, i) => [e, key(e), i]).sort((p, q) => (p[1] - q[1]) || (p[2] - q[2])); if (o.some((x, k) => x[0] !== ch[k])) for (const x of o) si.appendChild(x[0]); };
  /* Reese: sus filas de knobs pasan a las mismas secciones del synth */
  const rzConv = () => document.querySelectorAll('.rzc>.kr').forEach(kr => { if (![...kr.children].length || ![...kr.children].every(isC)) return; const w = el('div', 'secs'), s = mkSec('', 'nt'); for (const c of [...kr.children]) s.lastChild.appendChild(c); w.appendChild(s); const n = [...s.lastChild.children].reduce((a, e) => a + (e.classList.contains('sl') ? 2 : 1), 0); w.style.width = (Math.min(10, n + 1) * 58) + 'px'; w.style.maxWidth = '100%'; kr.replaceWith(w); });
  const one = wrap => { if (wrap.closest('#scanctl,#stage')) { wrap.dataset.sg = String(wrap.querySelectorAll('.kn,.tg,.sl').length) + '/' + wrap.children.length; return; } const secs = [...wrap.children].filter(x => x.classList.contains('sec')); if (!secs.length) { wrap.dataset.sg = String(wrap.querySelectorAll('.kn,.tg,.sl').length) + '/' + wrap.children.length; return; }
    let envS = secs.find(x => /env/i.test(x.firstChild.textContent)), outS = secs.find(x => x.classList.contains('outsec') || /^output$/i.test(x.firstChild.textContent.trim()));
    const mvL = []; for (const s of secs) { const si = s.querySelector('.si'); if (si && s !== outS && s !== envS) for (const e of si.children) if (lvK(e) >= 0 || envK(e) >= 0) mvL.push(lab(e).trim().toLowerCase()); }
    const rep = new Set(mvL).size < mvL.length;   /* filas repetidas (una por nota / por pista): no se reparte, solo se colorea */
    if (!rep) for (const s of secs) { if (s === envS || s === outS) continue; const si = s.querySelector('.si'); if (!si) continue; const ch = [...si.children];
      const lv = ch.filter(e => lvK(e) === 0 || lvK(e) === 2), pans = lv.length && ch.some(e => lvK(e) === 2) ? ch.filter(e => lvK(e) === 1) : [], ev = ch.filter(e => envK(e) >= 0);
      const mv = lv.concat(pans); if (mv.length && mv.length < ch.length || (mv.length === ch.length && s.classList.contains('nt'))) { if (!outS) { outS = mkSec('Output', 'outsec'); wrap.appendChild(outS); } for (const e of mv) outS.lastChild.appendChild(e); }
      else if (mv.length === ch.length && mv.length) { if (outS && outS !== s) { for (const e of mv) outS.lastChild.appendChild(e); } else { s.classList.add('outsec'); outS = s; } }
      if (ev.length >= 2 && ev.length === si.children.length) { if (!envS) envS = s; }
      else if (ev.length >= 2 && ev.length < si.children.length) { if (!envS) { envS = mkSec('Envelope', ''); wrap.appendChild(envS); } for (const e of ev) envS.lastChild.appendChild(e); }
      if (!si.children.length) s.remove(); }
    const all = [...wrap.children].filter(x => x.classList.contains('sec'));
    for (const s of all) { s.classList.remove('sc-s', 'sc-e', 'sc-l'); const t = s.firstChild.textContent, si = s.querySelector('.si'); const k = s === outS || s.classList.contains('outsec') ? 2 : (s === envS || /env/i.test(t)) ? 1 : 0;
      s.classList.add(['sc-s', 'sc-e', 'sc-l'][k]); s.dataset.sk = k; if (k === 1) sortBy(si, e => { const v = envK(e); return v < 0 ? 9 : v; }); if (k === 2) sortBy(si, e => { const v = lvK(e); return v < 0 ? 3 : v; }); }
    sortBy(wrap, e => e.classList.contains('sec') ? +e.dataset.sk : -1);
    wrap.dataset.sg = String(wrap.querySelectorAll('.kn,.tg,.sl').length) + '/' + wrap.children.length; };
  let busy = 0, pend = 0;
  const run = () => { pend = 0; busy = 1; try { rzConv(); let ch = 0; document.querySelectorAll('.secs').forEach(w => { const sg = String(w.querySelectorAll('.kn,.tg,.sl').length) + '/' + w.children.length; if (w.dataset.sg !== sg) { one(w); ch = 1; } });
      if (ch) { const G = window.__rg; if (G) { G.watchGrids(); G.applyVis(); requestAnimationFrame(G.regrid); } } } catch (err) { console.warn('secStyle', err); } busy = 0; };
  window.secStyle = run;
  new MutationObserver(() => { if (!busy && !pend) pend = requestAnimationFrame(run); }).observe(document.body, { childList: true, subtree: true });
  if (document.readyState === 'loading') addEventListener('DOMContentLoaded', () => setTimeout(run, 0)); else setTimeout(run, 0); })();
'''
i=s.index('</style>'); s=s[:i]+CSS+s[i:]
a="addEventListener('resize', () => requestAnimationFrame(regrid));"; assert s.count(a)==1; s=s.replace(a,a+" window.__rg = { regrid, applyVis, watchGrids };")
old='(wrap.clientWidth + 2) / (CELL + 2)'; assert s.count(old)==1; s=s.replace(old,'(wrap.clientWidth + 6) / (CELL + 6)')
j=s.rindex('</script>'); s=s[:j]+JS+s[j:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
