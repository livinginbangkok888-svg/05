# SUB: fuera el sidechain propio del sub; el SUB pasa a ser un destino de SENDS (como Pad, Grains…) y tiene canal en el Mixer.
import sys
p_in, p_out = sys.argv[1], sys.argv[2]
s = open(p_in, encoding='utf-8').read()
def rep(old, new, start=0):
    global s
    i = s.find(old, start); assert i >= 0, ('no', old[:70]); assert s.find(old, i + 1) < 0, ('dup', old[:70]); s = s[:i] + new + s[i + len(old):]
# --- motor de la web
rep("mL += y; mR += y; this.sbY = y;", "{ const ga = this.sbGa; if (ga) y *= ga[this.xi]; } mL += y; mR += y; this.sbY = y;")
rep("if (t < 0 || t > 7 || k < 0 || k > 11) continue;", "if (t < 0 || t > 7 || k < 0 || k > 12) continue;")
rep("this.dsU = new Uint8Array(12)", "this.dsU = new Uint8Array(13); this.sbG = new Float64Array(2048).fill(1); this.mtrSb = 0")
rep("this.xg = new Float64Array(12).fill(1)", "this.xg = new Float64Array(13).fill(1)")
rep("xgU = this.xgU || (this.xgU = new Uint8Array(12))", "xgU = this.xgU || (this.xgU = new Uint8Array(13))")
i = s.find("this.xgU = new Uint8Array(12)"); s = s[:i] + "this.xgU = new Uint8Array(13)" + s[i + len("this.xgU = new Uint8Array(12)"):]
rep("for (let k = 0; k < 12; k++) if (dsU[k]) xg[k] = xOn && xgU[k] ? xg[k] : 1;", "for (let k = 0; k < 13; k++) if (dsU[k]) xg[k] = xOn && xgU[k] ? xg[k] : 1;")
rep("XS.step(n);", "XS.step(n); this.sbG[n] = this.xg[12];")
rep("DR.scan(); DR.vAny = 0; DR.pAny = 0;", "DR.sbGa = this.sbG; DR.scan(); DR.vAny = 0; DR.pAny = 0;")
rep("DR.xi = n; DR.step(L[n], R[n]);", "DR.xi = n; DR.step(L[n], R[n]); if (DR.sbY) { const a_ = Math.abs(DR.sbY) * S[I.dr_lvl] * (XO ? 0.5 : 2.5); if (a_ > this.mtrSb) this.mtrSb = a_; }")
rep("z[19]=this.mD||0", "z[19]=this.mD||0;z[22]=E0.mtrSb||0;E0.mtrSb=0")
# --- interfaz: SUB sin sidechain propio
rep("return { t: 'gsub', a: [b.on, b.fol, b.trk, ...b.q], s: b.s, len: b.len };", "return { t: 'gsub', a: [b.on, b.fol, b.trk, ...b.q.map((x, i) => SBK[i] && SBK[i][0] === 'duck' ? 0 : x)], s: b.s, len: b.len };")
rep(", ['Sidechain from the kick', ['duck', 'drel']]]", "]")
# --- SENDS: SUB como destino (índice 12), en la columna de los sonidos
rep("const DN_DST = ['Pad', 'Grains 1', 'Grains 2', 'Grains 3', 'G-Glitch', 'Arp', 'Chops', 'Vocoder', 'Delay', 'Delay 2', 'Reverb', 'Stretch verb'];",
    "const DN_DST = ['Pad', 'Grains 1', 'Grains 2', 'Grains 3', 'G-Glitch', 'Arp', 'Chops', 'Vocoder', 'Delay', 'Delay 2', 'Reverb', 'Stretch verb', 'Sub'];")
rep("rc: Array.from({ length: 12 }, dnCurve), sfx: new Array(12).fill(0)", "rc: Array.from({ length: 13 }, dnCurve), sfx: new Array(13).fill(0)")
rep("if (!(t >= 0 && t < 8 && k >= 0 && k < 12)) continue;", "if (!(t >= 0 && t < 8 && k >= 0 && k < 13)) continue;")
rep("x.rc.slice(0, 12).forEach", "x.rc.slice(0, 13).forEach")
rep("DN.sfx = x.sfx.slice(0, 12).map(v => v ? 1 : 0).concat(new Array(12).fill(0)).slice(0, 12);", "DN.sfx = x.sfx.slice(0, 13).map(v => v ? 1 : 0).concat(new Array(13).fill(0)).slice(0, 13);")
rep("DN_DST.forEach((n, k) => { const b = dnBox(n, k >= 8 ? 'fxr' : ''); b.dataset.dnl = k;", "[0, 1, 2, 3, 4, 5, 6, 7, 12, 8, 9, 10, 11].forEach(k => { const n = DN_DST[k], b = dnBox(n, k >= 8 && k < 12 ? 'fxr' : ''); b.dataset.dnl = k;")
rep("Drop a drum here to connect it.'; b.onclick = () => { sel = { k }; commit(); }; B.L.appendChild(b); B.boxesL.push(b); });", "Drop a drum here to connect it.'; b.onclick = () => { sel = { k }; commit(); }; B.L.appendChild(b); B.boxesL[k] = b; });")
# --- Mixer: canal SUB (fader = nivel del sub)
rep("const dr = grp('DRUMS', 9);", "const dr = grp('DRUMS', 10);")
rep("    if (I.dr_lvl !== undefined) { const d = PD[I.dr_lvl]; dr.appendChild(strip('Drums bus'",
    "    if (window.drSub && typeof SBK !== 'undefined') { const li = SBK.findIndex(d => d[0] === 'lvl'); dr.appendChild(strip('SUB', '#9b59d0', 22, () => window.drSub().q[li], v => { const b = window.drSub(); b.q[li] = v; drMsg(window.drSubMsg()); }, 0, 1.5)); }\n    if (I.dr_lvl !== undefined) { const d = PD[I.dr_lvl]; dr.appendChild(strip('Drums bus'")
open(p_out, 'w', encoding='utf-8').write(s); print('ok', len(s))
