# Pulido de mercado: un solo sistema (grises, esquinas, espacios, interruptores, filtros con curva) y páginas de FX ordenadas
import sys
p=sys.argv[1]; s=open(p,encoding='utf-8').read()
assert 'uiPolish' not in s
def rep(o,n,c=1):
    global s
    k=s.count(o); assert k==c,(k,o[:90]); s=s.replace(o,n)
rep("const W = B * K, ns = need.map(n => Math.min(W, Math.ceil(n / B) * B));","const W = C, ns = need.map(n => Math.min(W, Math.ceil(n / B) * B));")
rep("wrap.style.gridTemplateColumns = 'repeat(' + W + ', ' + CELL + 'px)';","wrap.style.setProperty('grid-template-columns', 'repeat(' + W + ', minmax(' + CELL + 'px, 1fr))', 'important');")
rep("const C = Math.max(1, Math.floor((wrap.clientWidth + 6) / (CELL + 6)))","const C = Math.max(1, Math.floor((wrap.clientWidth + 10) / (CELL + 10)))")
rep("s.querySelector('.si').style.gridTemplateColumns = 'repeat(' + ns[i] + ', 1fr)'; }); }); }","{ const si_ = s.querySelector('.si'), nn_ = [...si_.children].reduce((a, e) => a + (getComputedStyle(e).display === 'none' ? 0 : e.classList.contains('sl') ? 2 : 1), 0), rows_ = Math.max(1, Math.ceil(nn_ / ns[i])), b_ = nn_ > ns[i] ? Math.max(2, Math.ceil(nn_ / rows_)) : ns[i]; si_.style.gridTemplateColumns = 'repeat(' + b_ + ', minmax(0, 1fr))'; } }); }); }")
rep("function applyTheme() { document.documentElement.dataset.theme = X.theme;","function applyTheme() { if (window.__thLock === undefined) window.__thLock = 'light'; X.theme = window.__thLock; document.documentElement.dataset.theme = X.theme;")
rep("$('#theme').onclick = () => { X.theme = X.theme === 'dark' ? 'light' : 'dark';","$('#theme').onclick = () => { X.theme = X.theme === 'dark' ? 'light' : 'dark'; window.__thLock = X.theme;")
rep("$('#theme').textContent = X.theme === 'dark' ? 'Light' : 'Dark';","$('#theme').textContent = X.theme === 'dark' ? '☀' : '☾'; $('#theme').title = X.theme === 'dark' ? 'Light theme' : 'Dark theme';")
rep("window.__rg = { regrid, applyVis, watchGrids, setP, P };","window.__rg = { regrid, applyVis, watchGrids, setP, P, pctl, hook, cardUpds };")
# cada control guarda cómo leer su valor (para las curvas de filtro)
rep("function ctl(o) {\n  if (Array.isArray(o.kind)) return enumCtl(o);\n  const db = o.kind === 'g', e = el('div', 'kn');",
    "function ctl(o) {\n  if (Array.isArray(o.kind)) { const r_ = enumCtl(o); r_._get = o.get; r_._o = o; return r_; }\n  const db = o.kind === 'g', e = el('div', 'kn'); e._get = o.get; e._o = o;")
# Chops: al encenderlo sin sample carga el coro integrado (si no, todos sus knobs se quedan apagados)
rep("depG('CHOPS', () => !!ovs[5], 'Un sample cargado en Chops (Load sample o Built-in choir)', ['ch_on']);",
    "depG('CHOPS', () => !!ovs[5], 'Un sample cargado en Chops (Load sample o Built-in choir)', ['ch_on']); hook('ch_on', (v, h) => { if (!h && v >= 1 && !ovs[5] && typeof loadChoir === 'function') loadChoir(); });")
CSS=("\n/* === sistema único: 2 grises (diseño / envolvente) + azul (salida), esquinas de 2 px, 6 px entre bloques === */\n"
":root{--scS:var(--well);--scE:color-mix(in srgb,var(--ink) 7%,var(--well))}html[data-theme=dark]{--scS:var(--well);--scE:color-mix(in srgb,var(--ink) 7%,var(--well))}"
".sec{border-radius:2px!important}.sbcard,.rzc{border-radius:2px!important}"
".drtg2,.drperf,.sbb,.drkeyw{border-radius:2px!important}"
".outsec{box-shadow:none!important}.card h3 button.rbt:not(.on){color:var(--ink)!important}"
".sec.sc-l{box-shadow:none!important}"
"#scanctl .sec{background:var(--scS)!important}"
".page .syonly.hid,.page .fxhide{display:none!important}.page.drmode .syonly{display:none!important}"
"/* curva pequeña de filtro (2 celdas, como un menú) */"
".sec .si>.fcv{display:flex!important;flex-direction:column;justify-content:flex-start;padding:4px 4px 0!important}"
".fcv canvas{width:100%;height:36px;display:block;border:1px solid var(--line);border-radius:2px;background:var(--bg)}"
".fcv b{font-size:10px;line-height:12px;text-align:center;color:var(--dim);font-weight:400;margin-top:6px}"
".fcvr{display:inline-flex;flex-direction:column;vertical-align:middle;margin-left:8px;width:104px}.fcvr canvas{width:104px;height:36px;display:block;border:1px solid var(--line);border-radius:2px;background:var(--bg)}"
"/* Reese: mismas tarjetas que el resto */"
".rzc{border:1px solid var(--line)!important;background:var(--bg)!important;padding:0 6px 6px!important;box-shadow:none!important}"
".rzc>.rzh{display:flex!important;align-items:center;gap:8px;margin:0 -6px 6px!important;padding:5px 7px!important;height:23px;box-sizing:border-box;border-bottom:1px solid var(--line);font-family:inherit!important;font-size:10px!important;line-height:12px;font-weight:700!important;letter-spacing:0!important;text-transform:none!important;color:var(--ink)}"
".rzc>.rzh>span{order:0;flex:1}.rzc>.rzh>.tg{order:1;margin:0!important;padding:0!important}.rzc>.rzh>.tg b{display:none}"
".rzgrid{display:grid!important;grid-template-columns:repeat(12,minmax(0,1fr));gap:6px;align-items:start}.rzgrid>.rzc{grid-column:span 6;width:auto!important;margin:0!important}.rzgrid>.rzc.rzw{grid-column:1/-1}"
".rzc>.secs{width:auto!important}\n"".secs{gap:10px!important}.page{row-gap:14px!important;column-gap:10px!important}.page>.card,.drpage>.card{margin-bottom:0!important}"".fxchain{row-gap:14px!important}.fxmh{padding-top:10px!important}.page>.sect{margin-top:14px}"".sectd,.dvhelp,.rzhint,.nohelp,#help,.helpb{display:none!important}"".card.hason.poff:not(.off)>h3{background:var(--bg)!important;color:var(--ink)!important}.card.hason.poff:not(.off)>h3 .t,.card.hason.poff:not(.off)>h3 .rbt{color:var(--ink)!important}.card.poff>.cb{opacity:.42}"".card.act>h3{background:var(--live)!important}.card.act>h3,.card.act>h3 .t{color:#fff!important}"".rzc:has(>.rzh>.tg.on)>.rzh,.rzc.act>.rzh{background:var(--live)!important;color:#fff!important}"
)
i=s.index('</style>'); s=s[:i]+CSS+s[i:]
JS=r'''
/* ===== uiPolish: tarjetas que llenan la fila, interruptores coherentes, páginas FX ordenadas, curvas de filtro ===== */
(() => { const G = () => window.__rg; const mk = (t, c, x) => { const e = document.createElement(t); if (c) e.className = c; if (x != null) e.textContent = x; return e; };
  const ttl = c => ((c.querySelector(':scope>h3 .t') || {}).textContent || '').trim();
  const shown = e => e.offsetParent !== null || getComputedStyle(e).display !== 'none' && e.getClientRects().length > 0;
  /* 1) filas sin huecos: si en una fila sobra sitio, las tarjetas de esa fila se reparten el ancho */
  const spanOf = c => { if (!c.dataset.osp) { const g = c.style.gridColumn || ''; const m = /\bc(\d+)\b/.exec(c.className); c.dataset.osp = /1 \/ -1/.test(g) ? 12 : m ? m[1] : 12; } return +c.dataset.osp; };
  const colsOf = b => { let e = b; while (e && /subgrid/.test(getComputedStyle(e).gridTemplateColumns)) e = e.parentElement; return e ? (getComputedStyle(e).gridTemplateColumns || '').split(' ').filter(x => /px$/.test(x)).length : 0; };
  const pack = box => { const cols = colsOf(box); if (cols < 2) return; let row = [], sum = 0;
    const close = () => { if (!row.length) return; const left = cols - sum; if (left > 0) { const k = row.length; if (cols % k === 0 && row.every(c => spanOf(c) <= cols / k)) row.forEach(c => c._sp = cols / k); else row[k - 1]._sp += left; } for (const c of row) { const v = 'span ' + c._sp; if (c.style.gridColumn !== v) c.style.gridColumn = v; } row = []; sum = 0; };
    for (const c of box.children) { if (getComputedStyle(c).display === 'none') continue; if (!c.classList.contains('card')) { close(); continue; } const sp = Math.min(cols, spanOf(c)); if (sum + sp > cols) close(); c._sp = sp; row.push(c); sum += sp; } close(); };
  const packAll = () => { const boxes = new Set(); document.querySelectorAll('.card').forEach(c => { const b = c.parentElement; if (b && c.offsetParent !== null) boxes.add(b); }); boxes.forEach(b => { if (getComputedStyle(b).display === 'grid') pack(b); }); };
  /* 2) mismo interruptor en todas las tarjetas de un módulo (Arp, Chops, G-Glitch) */
  const SUBON = { 'Pattern & rhythm': 'ar_on', 'Filter & envelope': 'ar_on', 'Per-note random': 'ar_on', 'Key tracking': 'ar_on', 'Melody': 'ar_on', 'Slicing': 'ch_on', 'Rhythm': 'ch_on', 'Pitch': 'ch_on', 'Variation': 'ch_on', 'Tone': 'ch_on', 'Trigger clock': 'gg_on' };
  const subOn = () => { const g = G(); if (!g || !g.pctl) return; document.querySelectorAll('.page .card:not(.hason)').forEach(c => { const id = SUBON[ttl(c)]; if (!id || c.dataset.sub || !(id in g.P)) return; const pg = c.closest('.page'); if (id === 'ch_on' && !(pg && pg.querySelector('.card.hason h3 .t') && [...pg.querySelectorAll('.card h3 .t')].some(t => t.textContent.trim() === 'Chops'))) return;
      c.dataset.sub = 1; const h = c.querySelector(':scope>h3'); c.classList.add('hason'); h.appendChild(g.pctl(id, '')); const upd = () => c.classList.toggle('off', !(g.P[id] >= 1)); g.hook(id, upd); g.cardUpds.push(upd); upd(); }); };
  /* 3) página FX: orden de la señal. Cadena → por nota → envíos → capas → máster. Routing fuera (se hace en el Mixer) */
  const RANK = [[/^Insert FX/, 0], [/^Per-note FX/, 20], [/^Note (reverb|crush|delay)$/, 22], [/^Send FX/, 30], [/^Delay$/, 32], [/^Delay 2$/, 33], [/^Reverb$/, 34], [/^Stretch verb$/, 35], [/^Pitch delay$/, 36], [/^Rhythm Echo/, 37], [/^Gate Box reverb/, 38], [/^Layer FX/, 40], [/^Crystal vocoder$/, 42], [/^Routing/, 50], [/^Outputs$/, 51], [/^Track FX/, 12], [/^Per drum/, 10], [/^Binaural/, 61], [/^Dynamix compressor/, 62], [/^Master EQ/, 63], [/^Master tone$/, 64], [/^Output spectrum$/, 65], [/^Master/, 60]];
  const keyOf = e => { if (e.classList.contains('fxchain')) return 2; if (e.classList.contains('card')) { const t = ttl(e); for (const [r, k] of RANK) if (r.test(t)) return k + 0.5; return 55; } if (e.classList.contains('sect')) { const t = e.textContent.trim(); for (const [r, k] of RANK) if (r.test(t)) return k; return 55; } const cs = e.querySelectorAll('.card'); for (const c of cs) { const t = ttl(c); for (const [r, k] of RANK) if (r.test(t)) return k + 0.5; } return 55; };
  let pdSect = null;
  const fxPage = () => { const fc = document.querySelector('.fxchain'); if (!fc) return; const pg = fc.parentElement;
    if (!pdSect) { pdSect = mk('div', 'sect dronly', 'Per drum'); pg.appendChild(pdSect); }
    if (pg.classList.contains('drmode')) { const bt = [...document.querySelectorAll('.drtcards .card h3 .t')].find(t => t.textContent.trim() === 'Binaural'), host = bt && bt.closest('.drtcards'); if (host && host.parentElement !== pg) pg.appendChild(host); }
    const kids = [...pg.children]; let last = null; const ks = kids.map((e, i) => { let k; if (e.classList.contains('sectd')) k = last == null ? 55 : last + 0.2; else { k = keyOf(e); if (e.classList.contains('sect')) last = k; } return [e, k, i]; });
    for (const [e, k] of ks) { if (k === 50 || k === 50.2 || k === 51.5) e.classList.add('fxhide'); if ((k >= 20 && k < 23) || (k >= 40 && k < 43)) e.classList.add('syonly'); }
    const o = ks.slice().sort((a, b) => a[1] - b[1] || a[2] - b[2]); if (o.some((x, i) => x[0] !== kids[i])) for (const x of o) pg.appendChild(x[0]); };
  /* 4) curvas de filtro pequeñas en todas las secciones con filtro */
  const L = (box, re) => [...box.children].find(e => e._get && re.test(((e.classList.contains('kn') ? e.querySelector('.kl') : e.querySelector('b')) || {}).textContent.trim()));
  const val = e => { try { return +e._get(); } catch (er) { return 0; } };
  const norm = e => { const o = e._o || {}; const v = val(e); return o.max > o.min ? (v - o.min) / (o.max - o.min) : v; };
  const txt = e => { const sel = e.querySelector('select'); if (sel && sel.selectedIndex >= 0) return sel.options[sel.selectedIndex].text; const o = e._o || {}; return Array.isArray(o.kind) ? String(o.kind[Math.round(val(e))] || '') : ''; };
  const kindOf = t => { t = t.toUpperCase(); return /NOTCH/.test(t) ? [3, 0] : /PEAK|BELL/.test(t) ? [4, 0] : /COMB/.test(t) ? [5, 0] : /FORMANT/.test(t) ? [6, 0] : /PHASER/.test(t) ? [7, 0] : /BASE/.test(t) ? [2, 0] : /BP|BAND/.test(t) ? [2, 0] : /HP|HIGH/.test(t) ? [1, /24/.test(t) ? 1 : 0] : /LP|LOW|LADDER/.test(t) ? [0, /24|LADDER/.test(t) ? 1 : 0] : [0, 0]; };
  const recipe = box => { const cut = L(box, /^(Cutoff|Freq|Base \/ freq)$/), lp = L(box, /^Lowpass$/), hp = L(box, /^Highpass$/), lo = L(box, /^Lo cut$/), hi = L(box, /^Hi cut$/), lc = L(box, /^Low cut$/);
    if (lp && hp) { const it = L(box, /^Intensity$/); return () => ({ on: !it || val(it) > 0, st: [[1, val(hp), 0, 0], [0, val(lp), 0, 0]], mix: it ? Math.max(0.15, val(it)) : 1 }); }
    if (lo && hi) return () => ({ on: true, st: [[1, val(lo), 0, 0], [0, val(hi), 0, 0]], mix: 1 });
    if (lc && !cut) return () => ({ on: true, st: [[1, val(lc), 0, 0]], mix: 1 });
    if (!cut || L(box, /^Gain$/)) return null; const ty = L(box, /^(Type|Filter)$/), ty2 = ty && /^Filter$/.test(((ty.querySelector('b') || ty.querySelector('.kl') || {}).textContent || '')) ? L(box, /^Type$/) : null, sl = L(box, /^Slope$/), rs = L(box, /^(Reso|Q|Reso \/ fb)$/), on = L(box, /^On$/);
    if (!ty && !rs) return null;
    return () => { let k = [0, 0], en = true; const tA = ty ? txt(ty) : '', tB = ty2 ? txt(ty2) : '';
      if (ty2) { en = !/^OFF$/i.test(tA); k = kindOf(tB); } else if (ty) { if (/^OFF$/i.test(tA)) en = false; else k = kindOf(tA); }
      if (sl && /24/.test(txt(sl))) k = [k[0], 1]; if (on && val(on) < 1) en = false; return { on: en, st: [[k[0], val(cut), rs ? Math.min(0.95, norm(rs)) : 0, k[1]]], mix: 1 }; }; };
  const mag = (kind, f, cut, res, slope) => { const ww = Math.tan(Math.PI * Math.min(f, 21000) / 48000) / Math.tan(Math.PI * Math.min(Math.max(cut, 10), 21000) / 48000), k = 2 - 1.8 * res, den = Math.sqrt((1 - ww * ww) ** 2 + (k * ww) ** 2); let m;
    if (kind === 5) m = 0.55 + 0.45 * Math.abs(Math.cos(Math.PI * f / Math.max(cut, 20))) * (1 + res); else if (kind === 6) { m = 0.12; for (const r of [1, 2.2, 3.6]) m += 1 / (1 + Math.abs(Math.log2(f / (cut * r))) * (8 + 10 * res)); } else if (kind === 7) m = Math.abs(Math.cos(2 * Math.atan(ww))) * 0.5 + 0.5;
    else m = kind === 0 ? 1 / den : kind === 1 ? ww * ww / den : kind === 2 ? k * ww / den : kind === 3 ? Math.abs(1 - ww * ww) / den : Math.abs(1 + (2 - k) * ww / den); return slope ? m * m : m; };
  const css = n => getComputedStyle(document.documentElement).getPropertyValue(n).trim();
  const draw = (c, r) => { const d = devicePixelRatio || 1, W = Math.max(20, Math.round(c.clientWidth * d)), H = Math.max(10, Math.round(c.clientHeight * d)); if (c.width !== W) c.width = W; if (c.height !== H) c.height = H; const g = c.getContext('2d'); g.clearRect(0, 0, W, H);
    g.strokeStyle = css('--line'); g.lineWidth = d; for (let q = 1; q < 4; q++) { g.beginPath(); g.moveTo(q * W / 4, 0); g.lineTo(q * W / 4, H); g.stroke(); } g.beginPath(); g.moveTo(0, H * 0.3); g.lineTo(W, H * 0.3); g.stroke();
    g.strokeStyle = css('--ink'); g.globalAlpha = r.on ? 1 : 0.3; g.lineWidth = 1.4 * d; g.beginPath();
    for (let x = 0; x <= W; x += d) { const f = 20 * Math.pow(1000, x / W); let m = 1; for (const [k, cut, res, sl] of r.st) m *= mag(k, f, cut, res, sl); m = 1 - r.mix + r.mix * m; const y = Math.min(H - 1, Math.max(1, H * (0.3 - 20 * Math.log10(Math.max(0.001, m)) / 60))); if (x) g.lineTo(x, y); else g.moveTo(x, y); } g.stroke(); g.globalAlpha = 1; };
  const FC = [];
  const NOCURVE = /^(Per-note random|Key tracking|Live|Melody|Generator|Scan)$/;
  const addCurves = () => { document.querySelectorAll('.sec>.si, .drfr').forEach(box => { if (box.dataset.fc || box.offsetParent === null) return; const card = box.closest('.card,.sbcard'); if (card && (card.querySelector('canvas.curve') || NOCURVE.test(ttl(card)))) { box.dataset.fc = 1; return; } const rf = recipe(box); box.dataset.fc = 1; if (!rf) return;
      const cv = mk('canvas'); let w; if (box.classList.contains('si')) { w = mk('div', 'sl fcv'); w.append(cv, mk('b', '', 'Curve')); box.insertBefore(w, box.firstChild); } else { w = mk('span', 'fcvr'); w.appendChild(cv); box.appendChild(w); } FC.push({ cv, rf, sig: '' }); }); };
  const drawAll = () => { for (const o of FC) { if (!o.cv.isConnected || o.cv.offsetParent === null) continue; const r = o.rf(), sg = JSON.stringify(r) + o.cv.clientWidth + (document.documentElement.dataset.theme || ''); if (sg !== o.sig) { o.sig = sg; draw(o.cv, r); } } };
  /* 5) Reese: tarjetas en la rejilla de 12 y títulos como el resto */
  const tcase = t => t.toLowerCase().replace(/(^|· )(\w)/g, (m, a, b) => a + b.toUpperCase()).replace(/\b(lfo|fx|eq|ott)\b/gi, x => x.toUpperCase()).replace(/\b([a-z])\b/g, x => x.toUpperCase());
  const ADSR = { A: 'Attack', D: 'Decay', S: 'Sustain', R: 'Release', H: 'Hold' };
  const s808 = () => { document.querySelectorAll('.sbgr').forEach(g => { const cs = [...g.children].filter(c => c.classList.contains('sbcard') && !c.classList.contains('rzc')); if (!cs.length || cs.some(c => !c.querySelector(':scope>.kr'))) return;
      const card = mk('div', 'sbcard rzc rzw'), h = mk('div', 'gqlt rzh'); h.appendChild(mk('span', '', '808')); card.appendChild(h); const w = mk('div', 'secs');
      for (const c of cs) { const sec = mk('div', 'sec'), si = mk('div', 'si'); sec.append(mk('div', 'st', ((c.querySelector('.gqlt') || {}).textContent || '').trim()), si); for (const k of [...c.querySelector('.kr').children]) si.appendChild(k); w.appendChild(sec); c.remove(); }
      card.appendChild(w); g.appendChild(card); }); };
  const reese = () => { s808(); document.querySelectorAll('.rzc').forEach(c => { if (/^Env/i.test(((c.querySelector(':scope>.rzh>span') || {}).textContent || ''))) c.querySelectorAll('.kl').forEach(l => { const t = l.textContent.trim(); if (ADSR[t]) l.textContent = ADSR[t]; }); }); document.querySelectorAll('.rzc').forEach(c => { const p = c.parentElement; if (p && !p.classList.contains('rzgrid')) p.classList.add('rzgrid'); const sp = c.querySelector(':scope>.rzh>span'); if (sp && !sp.dataset.tc) { sp.dataset.tc = 1; sp.textContent = tcase(sp.textContent); } if (/MATRIX/i.test(sp ? sp.textContent : '')) c.classList.add('rzw'); }); };

  /* tarjetas que dependen de un módulo apagado: se ven apagadas; LFOs/envolventes que no modulan nada: gris, si modulan: azul */
  const PARENT = { 'Trigger clock': 'gg_on', 'Chord grains': 'gg_on', 'Glitch machine': 'gg_on', 'Step sequencer': 'gg_on', 'Per-note random': 'ar_on', 'Key tracking': 'ar_on', 'Melody': 'ar_on' };
  const NONE = /^(sin destino|none|off|—|-|)$/i;
  const states = () => { const g = G(); if (!g) return; document.querySelectorAll('.page .card').forEach(c => { const id = PARENT[ttl(c)]; if (id) c.classList.toggle('poff', !(g.P[id] >= 1)); });
    document.querySelectorAll('.card, .rzc').forEach(c => { const h = c.querySelector(':scope>h3, :scope>.rzh'); if (!h) return; const t = ((h.querySelector('.t') || h.querySelector('span') || {}).textContent || '').trim(); if (!/^(LFO|Env [23])\b/i.test(t) || c.classList.contains('hason')) return;
      const sel = h.querySelector('select'); let on = !!(sel && sel.selectedIndex >= 0 && !NONE.test(sel.options[sel.selectedIndex].text.trim()));
      if (!on) { const root = c.closest('.page,.sbw,#drp') || document; root.querySelectorAll('select').forEach(x => { if (!on && x.selectedIndex >= 0 && x.options[x.selectedIndex].text.trim().toLowerCase() === t.toLowerCase() && !c.contains(x)) on = true; }); }
      c.classList.toggle('act', on); }); };
  /* todo en inglés y sin textos de explicación */
  const EN = { 'sin destino': 'none', 'Imagen o vídeo': 'Image or video', 'Imagen o video': 'Image or video', 'Ejemplo': 'Example', 'Generador': 'Generator', 'imagen de ejemplo': 'example image', 'Salida principal.': '' };
  const ES = /[áéíóúñ¿¡]/;
  const lang = () => { document.querySelectorAll('option').forEach(o => { const t = o.text.trim(); if (EN[t] !== undefined) o.text = EN[t]; });
    document.querySelectorAll('button, span, b, label, div').forEach(e => { if (e.children.length) return; const t = e.textContent.trim(); if (!t) return; if (EN[t] !== undefined) { e.textContent = EN[t]; return; }
      if (t.length > 60 && !e.closest('select,button,.kn,.sl,.tg,h3,#pname,.note')) e.classList.add('nohelp'); else if (ES.test(t) && !e.closest('select,.kn,input,#pname,.tn,.note,.ggstat,.rzps,#hint')) { const k = Object.keys(EN).find(x => t.startsWith(x + ' ')); if (k) e.textContent = EN[k] + t.slice(k.length); else e.classList.add('nohelp'); } });
    document.querySelectorAll('[title]').forEach(e => { if (ES.test(e.title)) e.removeAttribute('title'); }); document.querySelectorAll('[data-help]').forEach(e => e.removeAttribute('data-help')); };
  const bin = () => { const bt = [...document.querySelectorAll('.page.drmode .drtcards .card h3 .t')].find(t => t.textContent.trim() === 'Binaural'); if (bt) { const host = bt.closest('.drtcards'); if (host && host.style.gridColumn !== 'span 6') host.style.gridColumn = 'span 6'; } };
  let tk = 0; const tick = () => { try { states(); if (tk++ % 6 === 0) lang(); bin(); packAll(); subOn(); fxPage(); reese(); addCurves(); drawAll(); } catch (e) { console.warn('uiPolish', e); } };
  window.uiPolish = () => { tk = 0; tick(); }; setInterval(tick, 300); setTimeout(tick, 50); })();
'''
j=s.rindex('</script>'); s=s[:j]+JS+s[j:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
