# SENDS (sidechain): cuando hay Synth 2/3, sus sonidos aparecen aparte (Pad · 2 ...) con su propio cableado, y un botón Merge
# que hace que Synth 2 use exactamente los mismos sidechains que Synth 1
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n,c=1):
    global s
    assert s.count(o)==c,(s.count(o),o[:90]); s=s.replace(o,n)
rep("  const DN_DST = ['Pad', 'Grains 1', 'Grains 2', 'Grains 3', 'G-Glitch', 'Arp', 'Chops', 'Vocoder', 'Delay', 'Delay 2', 'Reverb', 'Stretch verb', 'Sub'];",
    "  const DN_DST = ['Pad', 'Grains 1', 'Grains 2', 'Grains 3', 'G-Glitch', 'Arp', 'Chops', 'Vocoder', 'Delay', 'Delay 2', 'Reverb', 'Stretch verb', 'Sub']; for (const j of [2, 3]) for (let k = 0; k < 13; k++) DN_DST.push(DN_DST[k] + ' · ' + j);")
rep("rc: Array.from({ length: 13 }, dnCurve), sfx: new Array(13).fill(0) }); };",
    "rc: Array.from({ length: 39 }, dnCurve), sfx: new Array(39).fill(0), mg: [0, 0, 0] }); };")
rep("if (Array.isArray(x.rc)) x.rc.slice(0, 13).forEach((c, i) => { DN.rc[i] = dnFix(c); }); if (Array.isArray(x.sfx)) DN.sfx = x.sfx.slice(0, 13).map(v => v ? 1 : 0).concat(new Array(13).fill(0)).slice(0, 13);",
    "if (Array.isArray(x.rc)) x.rc.slice(0, 39).forEach((c, i) => { DN.rc[i] = dnFix(c); }); if (Array.isArray(x.sfx)) DN.sfx = x.sfx.slice(0, 39).map(v => v ? 1 : 0).concat(new Array(39).fill(0)).slice(0, 39); if (Array.isArray(x.mg)) DN.mg = [0, x.mg[1] ? 1 : 0, x.mg[2] ? 1 : 0];")
rep("const dnSendMsg = () => { const c = [], fxs = {}; for (const key in DN.s) { const [t, k] = key.split(':').map(Number); if (!(t >= 0 && t < 8 && k >= 0 && k < 13)) continue; const o = dnConn(key), cv = dnCurveOf(key), sig = DN.mode === 1 ? 1 : 0, row = { t, k, len: cv.len, mix: o.mix, lut: dnLut(cv.pts), sig, sm: o.sm, sens: o.sens }; c.push(row);\n      if (k < 8 && DN.sfx[k]) {",
    "const dnSendMsg = (ln = 0) => { const c = [], fxs = {}, src = ln && DN.mg && DN.mg[ln] ? 0 : ln, o0 = src * 13; for (const key in DN.s) { const [t, k0] = key.split(':').map(Number), k = k0 - o0; if (!(t >= 0 && t < 8 && k >= 0 && k < 13)) continue; if (ln && k === 12) continue; const o = dnConn(key), cv = dnCurveOf(key), sig = DN.mode === 1 ? 1 : 0, row = { t, k, len: cv.len, mix: o.mix, lut: dnLut(cv.pts), sig, sm: o.sm, sens: o.sens }; c.push(row);\n      if (k < 8 && DN.sfx[k + o0]) {")
rep("for (const k of [8, 9, 10, 11]) if (!DN.s[r.t + ':' + k]) c.push(Object.assign({}, r, { k })); }",
    "for (const k of [8, 9, 10, 11]) if (!DN.s[r.t + ':' + (k + o0)]) c.push(Object.assign({}, r, { k })); }")
rep("const s_ = DRST.view === 'sends' && window.dnSendsSel && window.dnSendsSel(); let sc = null; if (s_ && DN.s[s_] !== undefined) {",
    "const s_ = !ln && DRST.view === 'sends' && window.dnSendsSel && window.dnSendsSel(); let sc = null; if (s_ && DN.s[s_] !== undefined && +s_.split(':')[1] < 13) {")
rep("const dnSendS = () => drMsg(dnSendMsg()); window.dnSendS = dnSendS;",
    "const dnSendS = () => { drMsg(dnSendMsg(0)); for (let j = 1; j < NL; j++) Host.msg(Object.assign(dnSendMsg(j), { ln: j })); }; window.dnSendS = dnSendS; window.dnSendMsgX = dnSendMsg;")
rep("window.dnMsgs = () => { const m = []; m.push(Object.assign(dnSendMsg(), { ln: 0 }));",
    "window.dnMsgs = () => { const m = []; m.push(Object.assign(dnSendMsg(0), { ln: 0 })); for (let j = 1; j < NL; j++) m.push(Object.assign(dnSendMsg(j), { ln: j }));")
old=("    [0, 1, 2, 3, 4, 5, 6, 7, 12, 8, 9, 10, 11].forEach(k => { const n = DN_DST[k], b = dnBox(n, k >= 8 && k < 12 ? 'fxr' : ''); b.dataset.dnl = k;\n"
"      if (k < 8) { const fx = el('button', 'dnfx', 'FX'); fx.title = 'Off: only the sound ducks (its delay / reverb tails stay). On: the sound AND the delay / reverb returns duck (sound with effects)'; fx.onpointerdown = ev => ev.stopPropagation(); fx.onclick = ev => { ev.stopPropagation(); DN.sfx[k] = DN.sfx[k] ? 0 : 1; commit(); }; b.insertBefore(fx, b.lastChild); }\n"
"      b.title = 'Click: draw this sound’s curve (used by cables set to R). Drop a drum here to connect it.'; b.onclick = () => { sel = { k }; commit(); }; B.L.appendChild(b); B.boxesL[k] = b; });\n")
new=("    let dnNL = 0; const buildL = () => { dnNL = NL; B.L.innerHTML = ''; B.boxesL.length = 0; if (!DN.mg) DN.mg = [0, 0, 0];\n"
"      for (let j = 0; j < NL; j++) { const o0 = j * 13;\n"
"        if (NL > 1) { const hd = el('div', 'dnlh', 'SYNTH ' + (j + 1)); if (j) { const mg = el('button', 'dnmg' + (DN.mg[j] ? ' on' : ''), 'Merge'); mg.title = 'Merge: Synth ' + (j + 1) + ' uses exactly the same sidechains as Synth 1'; mg.onclick = ev => { ev.stopPropagation(); DN.mg[j] = DN.mg[j] ? 0 : 1; if (sel && ((sel.c !== undefined && +sel.c.split(':')[1] >= o0) || (sel.k !== undefined && sel.k >= o0))) sel = null; buildL(); commit(); }; hd.appendChild(mg); } B.L.appendChild(hd); }\n"
"        if (j && DN.mg[j]) { B.L.appendChild(el('div', 'dnmgn', 'Same sidechains as Synth 1')); continue; }\n"
"        (j ? [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11] : [0, 1, 2, 3, 4, 5, 6, 7, 12, 8, 9, 10, 11]).forEach(k0 => { const k = k0 + o0, n = NL > 1 ? DN_DST[k0] : DN_DST[k], b = dnBox(n, k0 >= 8 && k0 < 12 ? 'fxr' : ''); b.dataset.dnl = k;\n"
"      if (k0 < 8) { const fx = el('button', 'dnfx', 'FX'); fx.title = 'Off: only the sound ducks (its delay / reverb tails stay). On: the sound AND the delay / reverb returns duck (sound with effects)'; fx.onpointerdown = ev => ev.stopPropagation(); fx.onclick = ev => { ev.stopPropagation(); DN.sfx[k] = DN.sfx[k] ? 0 : 1; commit(); }; b.insertBefore(fx, b.lastChild); }\n"
"      b.title = 'Click: draw this sound’s curve (used by cables set to R). Drop a drum here to connect it.'; b.onclick = () => { sel = { k }; commit(); }; B.L.appendChild(b); B.boxesL[k] = b; }); } };\n"
"    buildL(); setInterval(() => { if (NL !== dnNL) { buildL(); try { commit(); } catch (e) {} } }, 600);\n")
rep(old,new)
CSS="<style>.dnlh{display:flex;align-items:center;gap:8px;font-size:10px;font-weight:600;letter-spacing:.12em;opacity:.75;margin:8px 0 4px}.dnlh:first-child{margin-top:0}.dnlh .dnmg{letter-spacing:0;font-weight:500;height:20px;padding:0 8px}.dnlh .dnmg.on{background:var(--ink);color:var(--bg)}.dnmgn{font-size:11px;opacity:.6;padding:6px 2px}</style>"
i=s.rindex('</body>'); s=s[:i]+CSS+s[i:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
