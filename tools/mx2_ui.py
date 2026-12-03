# MIXER: synth 1 / synth 2 (/3) partidos en filas, botón Solo en cada canal, canales más estrechos para que quepa todo
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n,c=1):
    global s
    assert s.count(o)==c,(s.count(o),o[:90]); s=s.replace(o,n)
rep("window.mxToggle = (() => { let box = null, tm = 0, drag = 0, raf = 0; const ST = [];",
    "window.mxToggle = (() => { let box = null, tm = 0, drag = 0, raf = 0; const ST = [], SOLO = new Set(), SV = new Map(); let lastNL = 0, lastPn = null;")
rep("  const s0 = (id, v) => { if (LN === 0 || SHAREDP.includes(id) || !LS[0]) setP(id, v); else { LS[0].p[id] = v; Host.msg({ t: 'p', k: I[id], v, ln: 0 }); } };",
    "  const s0 = (id, v) => { if (LN === 0 || SHAREDP.includes(id) || !LS[0]) setP(id, v); else { LS[0].p[id] = v; Host.msg({ t: 'p', k: I[id], v, ln: 0 }); } };\n"
    "  const gj = (j, id) => j === 0 ? g0(id) : LN === j ? P[id] : LS[j] ? LS[j].p[id] : 0;\n"
    "  const sj = (j, id, v) => { if (j === 0) return s0(id, v); if (LN === j || SHAREDP.includes(id)) setP(id, v); else if (LS[j]) { LS[j].p[id] = v; Host.msg({ t: 'p', k: I[id], v, ln: j }); } };\n"
    "  /* SOLO: se oyen los canales en solo (y el bus que los lleva); el resto baja a 0 y vuelve a su nivel al quitar el solo */\n"
    "  const solo = () => { const any = SOLO.size > 0; for (const S of ST) { if (!S.sid || !S.set) continue; let on = true;\n"
    "      if (any) { if (S.isBus) on = SOLO.has(S.sid) || ST.some(x => x.bus === S.isBus && SOLO.has(x.sid)); else { const bS = ST.find(x => x.isBus === S.bus); on = SOLO.has(S.sid) || (bS && SOLO.has(bS.sid)) || !ST.some(x => x.bus === S.bus && x !== S && SOLO.has(x.sid)); } }\n"
    "      if (!on && !SV.has(S.sid) && S.c.mv === undefined) { const v = S.get(); SV.set(S.sid, typeof v === 'number' ? v : 1); S.set(0); } else if (on && SV.has(S.sid)) { S.set(SV.get(S.sid)); SV.delete(S.sid); }\n"
    "      S.c.classList.toggle('mxsm', SV.has(S.sid)); if (S.so) S.so.classList.toggle('on', SOLO.has(S.sid)); S.c.upd(); } };")
rep("const strip = (name, col, mi, get, set, lo, hi, stereo) => { const c = mk('div', 'mxs');",
    "const strip = (name, col, mi, get, set, lo, hi, stereo, sid, bus, isBus) => { const c = mk('div', 'mxs');")
rep("    c.append(nm, led, pkT, body, lab); if (mu) c.appendChild(mu);\n    const S = { c, cv, led, pkT, mi, stereo, v: [0, 0], hold: -120, ht: 0, clip: 0, f, lab, get };",
    "    let so = null; if (mu && sid) { so = mk('button', 'mxmu mxso', 'S'); so.title = 'Solo: hear only this channel (click more channels to add them)'; so.onclick = () => { if (SOLO.has(sid)) SOLO.delete(sid); else SOLO.add(sid); solo(); }; }\n"
    "    c.append(nm, led, pkT, body, lab); if (mu) { const mr = mk('div', 'mxms'); mr.appendChild(mu); if (so) mr.appendChild(so); c.appendChild(mr); }\n"
    "    const S = { c, cv, led, pkT, mi, stereo, v: [0, 0], hold: -120, ht: 0, clip: 0, f, lab, get, set: set ? v => { set(v); if (f) { f.value = toQ(v); lab.textContent = dbs(v) + ' dB'; } } : null, sid, bus, isBus, so };")
rep("c.upd = () => { if (f && get && !drag && c.mv === undefined) {","c.upd = () => { if (f && get && !drag && c.mv === undefined && !(sid && SV.has(sid))) {")
SYW="const sy = grp('SYNTH', SYN.length); for (const [id, n, mi] of SYN) { const d = PD[I[id]]; sy.appendChild(strip(n, mi === 10 ? '#e0a030' : '#4f8cff', mi, () => g0(id), v => s0(id, v), d[2], d[3])); }"
SYP="const sy = grp('SYNTH', SYN.length); for (const [id, n, mi] of SYN) { const d = PD[I[id]], c = strip(n, mi === 10 ? '#e0a030' : '#4f8cff', mi, () => g0(id), v => s0(id, v), d[2], d[3]); if (PLUG && mi >= 0 && mi < 10 && I[OSY[mi]] !== undefined) { const oid = OSY[mi]; c.appendChild(osel(8, () => g0(oid) | 0, v => s0(oid, v))); } sy.appendChild(c); }"
rep(SYW if SYW in s else SYP,
    "lastNL = NL; const sy = grp(NL > 1 ? 'SYNTH 1' : 'SYNTH', SYN.length), syG = sy.parentNode; if (NL > 1) syG.classList.add('mx2');\n"
    "    for (let j = 0; j < NL; j++) { let r = sy; if (j) { syG.appendChild(mk('div', 'mxgt mxgt2', 'SYNTH ' + (j + 1))); r = mk('div', 'mxgr'); syG.appendChild(r); } const base = j ? 24 + (j - 1) * 11 : 0;\n"
    "      for (const [id, n, mi] of SYN) { const d = PD[I[id]], out = mi === 10, c = strip(n, out ? '#e0a030' : j ? '#8b6cf0' : '#4f8cff', mi < 0 ? -1 : base + mi, () => gj(j, id), v => sj(j, id, v), d[2], d[3], 0, 's' + j + ':' + id, out ? null : 'S' + j, out ? 'S' + j : null);"
    + (" if (PLUG && j === 0 && mi >= 0 && mi < 10 && I[OSY[mi]] !== undefined) { const oid = OSY[mi]; c.appendChild(osel(8, () => g0(oid) | 0, v => s0(oid, v))); }" if SYW not in s else "") + " r.appendChild(c); } }")
rep("strip((t + 1) + ' ' + (k ? k.name : ''), '#38b06a', 11 + t, () => g0('mx_d' + (t + 1)), v => s0('mx_d' + (t + 1), v), 0, 4)",
    "strip((t + 1) + ' ' + (k ? k.name : ''), '#38b06a', 11 + t, () => g0('mx_d' + (t + 1)), v => s0('mx_d' + (t + 1), v), 0, 4, 0, 'd' + t, 'D', null)")
rep("dr.appendChild(strip('Drums bus', '#e0a030', 19, () => g0('mx_db'), v => s0('mx_db', v), 0, 4));",
    "dr.appendChild(strip('Drums bus', '#e0a030', 19, () => g0('mx_db'), v => s0('mx_db', v), 0, 4, 0, 'db', null, 'D'));")
rep("ms.appendChild(strip('SUB', '#9b59d0', 22, () => g0('mx_sb'), v => s0('mx_sb', v), 0, 4));",
    "ms.appendChild(strip('SUB', '#9b59d0', 22, () => g0('mx_sb'), v => s0('mx_sb', v), 0, 4, 0, 'sb', null, 'SB'));")
rep("ms.appendChild(strip('Master', '#e04848', 20, () => g0('mout'), v => s0('mout', v), 0, 4, 1)); upd(); };",
    "ms.appendChild(strip('Master', '#e04848', 20, () => g0('mout'), v => s0('mout', v), 0, 4, 1)); solo(); upd(); };")
rep("  setInterval(() => { if (box && box.style.display !== 'none') upd(); }, 500);",
    "  setInterval(() => { if (lastPn !== X.pname) { lastPn = X.pname; SOLO.clear(); SV.clear(); } for (const k of [...SV.keys()]) { const j = +((k.match(/^s(\\d):/) || [])[1]); if (j >= NL) SV.delete(k); } for (const k of [...SOLO]) { const j = +((k.match(/^s(\\d):/) || [])[1]); if (j >= NL) SOLO.delete(k); } if (box && box.style.display !== 'none') { if (NL !== lastNL) build(); upd(); } }, 500);")
CSS=("<style>#mixer .mxr{gap:18px!important}#mixer .mxgr{gap:4px!important}#mixer .mxs{min-width:48px!important;padding:4px!important}#mixer .mxn{font-size:10px!important}"
     "#mixer .mxms{display:flex;gap:2px;margin-top:4px}#mixer .mxms .mxmu{flex:1;margin-top:0}#mixer .mxso.on{background:#e8c33a!important;color:#000!important;border-color:#c9a21c!important}#mixer .mxs.mxsm{opacity:.45}"
     "#mixer .mxg.mx2 .mxb{min-height:60px}#mixer .mxg.mx2 .mxgr{flex:1 1 0}#mixer .mxgt2{margin-top:10px}#mixer .mxg.mx2 .mxpk,#mixer .mxg.mx2 .mxv{height:13px;font-size:10px}"
     "#tabs button.tadd{text-overflow:clip!important;overflow:visible!important;padding:0!important;letter-spacing:0!important;font-size:14px!important}</style>")
i=s.rindex('</body>'); s=s[:i]+CSS+s[i:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
