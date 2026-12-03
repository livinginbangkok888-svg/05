# Interfaz: osciladores A/B del wavetable con los controles nuevos agrupados · Reese con los knobs ordenados por secciones
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n):
    global s
    assert s.count(o)==1,(s.count(o),o[:80]); s=s.replace(o,n)
rep("krow([p + 'pos', p + 'lvl', p + 'pan', p + 'oct', p + 'semi', p + 'fine', p + 'ph', p + 'rph', p + 'uni', p + 'det', p + 'blend', p + 'stw', p + 'wp', p + 'wa'], 'k8')",
    "krow([p + 'pos', p + 'wp', p + 'wa', p + 'oct', p + 'semi', p + 'fine', p + 'crs', p + 'uni', p + 'det', p + 'rng', p + 'um', p + 'blend', p + 'stk', p + 'mov', p + 'mrt', p + 'stw', p + 'pan', p + 'ph', p + 'rph', p + 'lvl'], 'k8')")
for L in 'ab':
    O=L.upper()
    rep('"Osc %s": [["Wave", ["%spos", "%swp", "%swa", "%sblend"]], ["Pitch", ["%soct", "%ssemi", "%sfine"]], ["Unison", ["%suni", "%sdet", "%sstw"]], ["Phase", ["%sph", "%srph"]], ["Output", ["%slvl", "%span"]]]'%((O,)+(L,)*14),
        '"Osc %s": [["Wave", ["%spos", "%swp", "%swa"]], ["Pitch", ["%soct", "%ssemi", "%sfine", "%scrs"]], ["Unison", ["%suni", "%sdet", "%srng", "%sum", "%sblend"]], ["Stack · motion", ["%sstk", "%smov", "%smrt"]], ["Stereo", ["%sstw", "%span"]], ["Phase", ["%sph", "%srph"]], ["Output", ["%slvl"]]]'%((O,)+(L,)*20))
# Reese: cajas con secciones
rep("const box = (title, onId, ids, pre) => { const c = el('div', 'sbcard rzc'), h = el('div', 'gqlt rzh'), kr = el('div', 'kr'); if (onId) h.appendChild(K(onId, '')); h.appendChild(el('span', '', title)); c.appendChild(h); if (pre) c.appendChild(pre); for (const x of ids) kr.appendChild(typeof x === 'string' ? K(x) : x); c.appendChild(kr); return c; };",
    "const box = (title, onId, ids, pre) => { const c = el('div', 'sbcard rzc'), h = el('div', 'gqlt rzh'), kr = el('div', 'kr'); if (onId) h.appendChild(K(onId, '')); h.appendChild(el('span', '', title)); c.appendChild(h); if (pre) c.appendChild(pre); if (Array.isArray(ids[0])) { const w = el('div', 'secs'); for (const [t, L] of ids) { const sec = el('div', 'sec'), si = el('div', 'si'); sec.append(el('div', 'st', t), si); for (const x of L) si.appendChild(typeof x === 'string' ? K(x) : x); w.appendChild(sec); } c.appendChild(w); return c; } for (const x of ids) kr.appendChild(typeof x === 'string' ? K(x) : x); c.appendChild(kr); return c; };")
rep("pgs.appendChild(box(nm, x + '_on', [x + '_wt', x + '_rt', x + '_pos', x + '_lvl', x + '_pan', x + '_oct', x + '_semi', x + '_fine', x + '_crs', x + '_uni', x + '_det', x + '_dm', x + '_rng', x + '_um', x + '_bl', x + '_wide', x + '_ph', x + '_rnd', x + '_stk', x + '_w1', x + '_w1a', x + '_w2', x + '_w2a', x + '_fms'], c)); }",
    "pgs.appendChild(box(nm, x + '_on', [['Wave', [x + '_wt', x + '_pos']], ['Warp', [x + '_w1', x + '_w1a', x + '_w2', x + '_w2a', x + '_fms']], ['Pitch', [x + '_oct', x + '_semi', x + '_fine', x + '_crs']], ['Unison', [x + '_uni', x + '_det', x + '_dm', x + '_rng', x + '_um', x + '_bl']], ['Stack · stereo', [x + '_stk', x + '_wide', x + '_pan']], ['Phase', [x + '_ph', x + '_rnd']], ['Output', [x + '_lvl', x + '_rt']]], c)); }")
rep("pgs.appendChild(box('SUB OSC', 'sub_on', ['sub_sh', 'sub_oct', 'sub_lvl', 'sub_pan', 'sub_drv', 'sub_do', 'sub_rt']));",
    "pgs.appendChild(box('SUB OSC', 'sub_on', [['Sound', ['sub_sh', 'sub_oct', 'sub_drv']], ['Output', ['sub_lvl', 'sub_pan', 'sub_rt', 'sub_do']]]));")
rep("pgs.appendChild(box('NOISE', 'n_on', ['n_lvl', 'n_col', 'n_pit', 'n_harm', 'n_wide', 'n_do', 'n_rt']));",
    "pgs.appendChild(box('NOISE', 'n_on', [['Sound', ['n_col', 'n_pit', 'n_harm']], ['Output', ['n_lvl', 'n_wide', 'n_rt', 'n_do']]]));")
rep("pgs.appendChild(box(f === 'f1' ? 'FILTER 1' : 'FILTER 2', f + '_on', [f + '_type', f + '_cut', f + '_res', f + '_drv', f + '_key', f + '_env', f + '_mor', f + '_mix']));",
    "pgs.appendChild(box(f === 'f1' ? 'FILTER 1' : 'FILTER 2', f + '_on', [['Filter', [f + '_type', f + '_cut', f + '_res', f + '_mor']], ['Tracking', [f + '_key', f + '_env']], ['Output', [f + '_drv', f + '_mix']]]));")
rep("pgs.appendChild(box('VOICE DRIVE', 'd_on', ['d_mode', 'd_pos', 'd_drv', 'd_bias', 'd_tone', 'd_mix']));",
    "pgs.appendChild(box('VOICE DRIVE', 'd_on', [['Mode', ['d_mode', 'd_pos']], ['Sound', ['d_drv', 'd_bias', 'd_tone']], ['Output', ['d_mix']]]));")
rep("Object.assign(SHORT, { d2mode: 'Mode',", "Object.assign(SHORT, { arng: 'Range', brng: 'Range', amrt: 'Rate', bmrt: 'Rate', amov: 'Motion', bmov: 'Motion', acrs: 'Coarse', bcrs: 'Coarse', aum: 'Mode', bum: 'Mode', astk: 'Stack', bstk: 'Stack' }); Object.assign(SHORT, { d2mode: 'Mode',")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
