# Rediseño "consola": cabecera por zonas (preset · motor · vista · transporte · utilidades), pestañas por flujo de señal,
# tipografía con una sola escala (9 / 10 / 11 px), botones con un solo estilo. Mantiene la base: blanco, negro, azul, 2 px.
import sys
s=open(sys.argv[1],encoding='utf-8').read(); assert 'uiRedesign' not in s
CSS=r"""
/* ===== rediseño: escala tipográfica 9/10/11, botones de un estilo, cabecera por zonas ===== */
#pages{scrollbar-gutter:stable}.card canvas,.lfo canvas,.sbcard canvas{max-width:100%}.card,.cb,.lfo,.lfo>*,.sec,.si,#lfos>*{min-width:0}.lfo canvas{width:100%!important;display:block}#tabs button:last-child{flex:0 0 32px!important}
:root{--f9:9px;--f10:10px;--f11:11px;--hb:24px}
body{font-family:"Inter",-apple-system,BlinkMacSystemFont,"Helvetica Neue",Arial,sans-serif;font-feature-settings:"tnum" 1;-webkit-font-smoothing:antialiased}
header#top{display:flex!important;flex-wrap:wrap;align-items:center;gap:6px 0;padding:8px 10px!important;min-height:44px;border-bottom:1px solid var(--line)}
header#top>.sp{display:none!important}
header#top .rz{display:flex;align-items:center;gap:6px;padding:0 12px;border-left:1px solid var(--line);min-height:28px}
header#top .rz:first-child{border-left:0;padding-left:0}
header#top .rz.grow{margin-left:auto}
header#top button,#tabs button,.card button,#bot button,.rzc button,#drp button{height:var(--hb);padding:0 9px;font-size:var(--f11);font-weight:500;border:1px solid var(--line);border-radius:2px;background:var(--bg);color:var(--ink);box-shadow:none;letter-spacing:0}
header#top button:hover,#tabs button:hover{border-color:var(--ink)}
header#top button.on,#mviews button.on{background:var(--ink)!important;color:var(--bg)!important;border-color:var(--ink)!important}
#mviews{display:inline-flex;gap:0}#mviews button{border-radius:0;margin-left:-1px;color:var(--ink)!important;background:var(--bg)!important;border-color:var(--line)!important}
#mviews button:first-child{border-radius:2px 0 0 2px;margin-left:0}#mviews button:last-child{border-radius:0 2px 2px 0}
header#top #mviews button.on{background:var(--ink)!important;color:var(--bg)!important;border-color:var(--ink)!important}header#top #mviews button:not(.on){background:var(--bg)!important;color:var(--ink)!important;border-color:var(--line)!important}
header#top #go{background:var(--live)!important;color:#fff!important;border-color:var(--live)!important;font-weight:600}
header#top #pname{min-width:180px;text-align:left;font-weight:600}
#logo{font-size:15px;font-weight:700;letter-spacing:-.02em}#logo small{font-size:var(--f9);color:var(--dim);font-weight:500;margin-left:4px}
#tabs{display:flex!important;gap:0!important;padding:8px 10px 0!important;border-bottom:1px solid var(--line)}
#tabs button{flex:1 1 0!important;min-width:0;height:28px;border-radius:2px 2px 0 0;border-bottom:0;margin-right:-1px;font-weight:600;padding:0 12px;color:var(--dim)}
#tabs button,#drp .drtabs button,.rztabs button{height:28px!important;padding:0 8px!important;white-space:nowrap;font-size:var(--f11)!important;font-weight:600!important;text-transform:none!important;letter-spacing:0!important;background:var(--well)!important;color:var(--ink)!important;border:1px solid var(--line)!important;border-radius:2px!important;box-shadow:none!important}
#tabs button.on,#drp .drtabs button.on,.rztabs button.on{background:var(--ink)!important;color:var(--bg)!important;border-color:var(--ink)!important}
#drp .drtabs,.rztabs{display:inline-flex!important;gap:4px!important}#tabs{gap:4px!important}#tabs button{margin-right:0!important;border-radius:2px!important;border-bottom:1px solid var(--line)!important}
.rztabs{margin:0 0 12px!important}
.fxmh{display:none!important}.fxmod{row-gap:10px!important}.fxchain{row-gap:16px!important}
.fxn{font-weight:700;color:var(--dim);margin-right:6px;font-variant-numeric:tabular-nums;cursor:grab}.card.hason:not(.off)>h3 .fxn{color:#fff!important;opacity:.7}
h3 .fxud{height:18px!important;min-width:18px;padding:0 4px!important;font-size:10px!important;margin-right:4px}
#pngx,#midiin,#meter,#clock,#rec{display:none!important}header#top #drsolo2,header#top #syonly2{height:20px!important;font-size:10px!important;padding:0 6px!important;font-weight:600}header#top .rz1>#go{margin-right:16px!important;margin-left:4px!important}header#top #visb.on{background:var(--ink)!important;color:var(--bg)!important}header#top{flex-wrap:nowrap!important}header#top .rz{padding:0 8px;gap:4px;flex-shrink:0}header#top .rz.grow{margin-left:auto}#pname{min-width:90px!important;max-width:96px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}header#top{display:grid!important;grid-template-columns:auto minmax(0,1fr) auto;align-items:center;column-gap:24px}header#top .rz{border-left:0!important;padding:0!important;gap:6px}header#top .rz0{justify-self:start}header#top .rz1{justify-self:center;padding:0 16px!important}header#top #mviews button{min-width:68px;padding:0 10px!important}@media (max-width:1599px){header#top{display:flex!important;flex-wrap:wrap!important;gap:6px 24px}header#top .rz2{margin-left:auto}}header#top .rz2{justify-self:end}header#top #topks,header#top #pbar{display:flex;align-items:center;gap:4px}header#top .rz2>#insp,header#top .rz2>#theme{margin-left:10px}header#top button{padding:0 5px}header#top .rz2{gap:4px!important}header#top #go,header#top #mviews button{height:32px!important;font-size:12px!important;font-weight:600!important}header#top #mviews button{min-width:84px!important}header#top #go{padding:0 14px!important}header#top #drsolo2,header#top #syonly2{height:26px!important;font-size:11px!important;padding:0 8px!important}
.card>h3{min-height:28px;padding:0 10px!important;font-size:var(--f11)!important;font-weight:600!important;letter-spacing:0}
.sec>.st,.fxmh .fx{font-size:var(--f9)!important;letter-spacing:.06em;text-transform:uppercase;font-weight:600!important;color:var(--dim)}
.sec.sc-l>.st{color:var(--scLa)!important}
.kn .kl,.tg b,.sl b{font-size:var(--f10)!important;color:var(--dim)}
.sect{font-size:var(--f9)!important;letter-spacing:.08em;text-transform:uppercase;font-weight:700;color:var(--ink)}
.fxmh .ti{font-size:var(--f11)}
.sec.nt{padding:6px 8px!important}.sec>.si>.pname{padding-left:2px}
.mxr>.mxg{min-width:0}
"""
JS=r"""
/* ===== uiRedesign: zonas de la cabecera y grupos de pestañas ===== */
(() => { const $id = i => document.getElementById(i);
  const ZONES = [['logo', 'topks'], ['drsolo2', 'syonly2', 'go', 'mviews'], ['pbar', 'insp', 'inspk', 'mut', 'cpf', 'clrmod', 'scratch', 'theme', 'visb']];
  const zones = () => { const h = document.getElementById('top'); if (!h || h.dataset.rz) return; h.dataset.rz = 1;
    { const g = window.__rg, d2 = $id('drsolo2'); if (g && d2 && !$id('syonly2')) { const b = document.createElement('button'); b.id = 'syonly2'; b.className = 'drsolo'; b.textContent = 'Synth only'; b.title = 'Hear only the synth (the drums are muted)';
        const upd = () => b.classList.toggle('on', !(g.P.dr_on >= 1)); b.onclick = () => { if (g.P.dr_solo >= 1) g.setP('dr_solo', 0); g.setP('dr_on', g.P.dr_on >= 1 ? 0 : 1); upd(); }; d2.addEventListener('click', () => { if (g.P.dr_on < 1) { g.setP('dr_on', 1); upd(); } }, true); g.hook('dr_on', upd); if (g.P.dr_solo >= 1) g.setP('dr_solo', 0); if (!(g.P.dr_on >= 1)) g.setP('dr_on', 1); upd(); d2.parentNode.insertBefore(b, d2.nextSibling); } }
    ZONES.forEach((ids, k) => { const z = document.createElement('div'); z.className = 'rz rz' + k; for (const i of ids) { const e = $id(i); if (e) z.appendChild(e); } if (z.children.length) h.appendChild(z); }); };
  const tabs = () => {};
  const short = () => document.querySelectorAll('.card>h3 .t, .sbt, .gqlt>span').forEach(t => { if (t.children.length) return; const x = t.textContent, i = x.indexOf(' — '); if (i > 0) t.textContent = x.slice(0, i); });
  const nohelp = () => document.querySelectorAll('span,div,small,p').forEach(e => { if (!e.dataset.nh && /^Faders are post/.test(e.textContent.trim()) && e.textContent.length < 400) { e.dataset.nh = 1; e.style.display = 'none'; } });
  const mixfit = () => document.querySelectorAll('.mxr').forEach(r => { if (r.offsetParent === null) return; r.style.overflowX = 'auto'; for (const g of r.children) if (g.scrollWidth > g.clientWidth + 2) g.style.flex = '0 0 ' + g.scrollWidth + 'px'; });
  const spacing = () => { const seen = new Set(); document.querySelectorAll('.card, .sbcard').forEach(c => { if (c.offsetParent === null) return; const p = c.parentElement; if (!p || seen.has(p)) return; seen.add(p); const d = getComputedStyle(p).display;
      if (p.classList.contains('fxmod') || p.classList.contains('fxchain')) return; if (/grid|flex/.test(d)) { if (p.style.rowGap !== '24px') { p.style.setProperty('row-gap', '24px', 'important'); p.style.setProperty('column-gap', '12px', 'important'); } } else for (const k of p.children) if ((k.classList.contains('card') || k.classList.contains('sbcard')) && k.style.marginBottom !== '24px') k.style.setProperty('margin-bottom', '24px', 'important'); }); };
  const TT = { OSC: 'Osc', FILTER: 'Filter', MOD: 'Mod', FX: 'FX', VOICE: 'Voice' };
  const rzTabs = () => document.querySelectorAll('.rztabs').forEach(t => { for (const b of t.children) if (TT[b.textContent.trim()] && b.textContent !== TT[b.textContent.trim()]) b.textContent = TT[b.textContent.trim()]; const w = t.parentElement; if (w && w.firstElementChild !== t) w.insertBefore(t, w.firstElementChild); });
  const LBL = { visb: 'Vis', insp: 'Inspire', inspk: '▾', cpf: 'Copy', scratch: 'Init', clrmod: 'Clear', drsolo2: 'Drums only' };
  const labels = () => { for (const k in LBL) { const e = $id(k); if (e && (!e.dataset.lb || k === 'visb') && !e.children.length && e.textContent !== LBL[k]) { e.dataset.lb = 1; e.title = e.textContent.trim(); e.textContent = LBL[k]; } } };
  /* sin filas huérfanas: si una sección parte en filas y la última queda casi vacía, reparte los controles por igual */
  const balance = () => {}; const balance_old = () => document.querySelectorAll('.sec>.si').forEach(si => { if (si.offsetParent === null) return; const kids = [...si.children].filter(k => getComputedStyle(k).display !== 'none'); const n = kids.reduce((a, k) => a + (k.classList.contains('sl') ? 2 : 1), 0);
      const m_ = /span (\d+)/.exec(si.parentElement.style.gridColumn || ''), cols = m_ ? +m_[1] : 0; if (cols < 2) return; if (n <= cols) { if (si.style.gridTemplateColumns && si.dataset.bal) { si.style.removeProperty('grid-template-columns'); delete si.dataset.bal; } return; } const rows = Math.ceil(n / cols), bal = Math.max(Math.ceil(n / rows), 2);
      const v = 'repeat(' + bal + ', minmax(0, 1fr))'; if (bal < cols && si.style.gridTemplateColumns !== v) { si.style.setProperty('grid-template-columns', v, 'important'); si.dataset.bal = 1; } });
  const run = () => { try { rzTabs(); labels(); balance(); spacing(); zones(); tabs(); short(); nohelp(); mixfit(); } catch (e) { console.warn('uiRedesign', e); } };
  window.uiRedesign = run;
  /* sin saltos: al cambiar de pestaña / vista todo se coloca ANTES de pintarse (mismo fotograma) */
  const lsig = () => [...document.querySelectorAll('.secs,.si')].filter(e => e.offsetParent).map(e => e.clientWidth + ':' + e.style.gridTemplateColumns).join('|');
  const sync = () => { try { if (window.secStyle) window.secStyle(); const g = window.__rg; if (window.uiPolish) window.uiPolish(); if (window.fxChainUI) window.fxChainUI(); run(); let last = ''; for (let i = 0; i < 4; i++) { if (g && g.regrid) g.regrid(); if (window.uiPolish) window.uiPolish(); balance(); const sg = lsig(); if (sg === last) break; last = sg; } } catch (e) { console.warn('uiSync', e); } };
  window.uiSync = sync;
  const kick = () => { sync(); requestAnimationFrame(() => { sync(); requestAnimationFrame(sync); }); };
  document.addEventListener('click', kick, false); document.addEventListener('change', kick, false);
  /* primera carga: no se enseña hasta que la primera pasada ha colocado todo */
  document.documentElement.style.visibility = 'hidden'; const show = () => { sync(); document.documentElement.style.visibility = ''; document.documentElement.classList.remove('booting'); };
  const prewarm = () => { try { const tb = [...document.querySelectorAll('#tabs button')].filter(b => b.textContent.trim() !== '+'), cur = tb.find(b => b.classList.contains('on')); for (const b of tb) { b.click(); sync(); } if (cur) { cur.click(); sync(); } } catch (e) { console.warn('prewarm', e); } };
  setTimeout(() => { prewarm(); sync(); requestAnimationFrame(() => requestAnimationFrame(show)); }, 60); setTimeout(() => { document.documentElement.style.visibility = ''; }, 2500); setTimeout(run, 0); setInterval(() => { labels(); balance(); spacing(); short(); mixfit(); }, 1000); })();
"""
i=s.index('</style>'); s=s[:i]+CSS+s[i:]
BOOT='<script>document.documentElement.dataset.theme="light";document.documentElement.classList.add("booting");</script><style>html[data-theme=light],html[data-theme=light] body{background:#fff}html[data-theme=dark],html[data-theme=dark] body{background:#000;color:#fff}html.booting body{visibility:hidden}</style>'
h=s.index('<head'); h=s.index('>',h)+1; s=s[:h]+BOOT+s[h:]
j=s.rindex('</script>'); s=s[:j]+JS+s[j:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
