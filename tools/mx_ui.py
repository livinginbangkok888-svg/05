import sys
p=sys.argv[1]; s=open(p,encoding='utf-8').read()
def rep(old,new,cnt=1):
    global s
    c=s.count(old); assert c==cnt,('count',c,old[:100]); s=s.replace(old,new)
# ---- tarjeta Distortion sin Hyper + tarjeta Hyper propia
rep("    { const b = card('fxs', 'Distortion', 4); b.appendChild(el('div', 'gqlt', 'Distortion · 15 modes, filter pre / post')); b.appendChild(krow(['drive', 'dsmode', 'dsmix', 'dspf', 'dsft', 'dsff', 'dsfq'].map(take), 'k4'));\n"
    "      b.appendChild(el('div', 'gqlt', 'Hyper / Dimension')); b.appendChild(krow(['hymix', 'hyrate', 'hydet', 'hyuni', 'hysize', 'hydmix'].map(take), 'k4')); }\n",
    "    { const b = card('fxs', 'Distortion', 4); b.appendChild(krow(['drive', 'dsmode', 'dsmix', 'dspf', 'dsft', 'dsff', 'dsfq'].map(take), 'k4')); }\n"
    "    mk('Hyper', ['hymix', 'hyrate', 'hydet', 'hyuni', 'hysize', 'hydmix']);\n")
rep("'Distortion': 'fon_drv',","'Distortion': 'fon_drv', 'Hyper': 'fon_hyp',")
rep("const DEF = { 'Distortion': [['drive', 0.3]],","const DEF = { 'Distortion': [['drive', 0.3]], 'Hyper': [['hymix', 0.5]],")
rep("['Distortion', 'rt_drv']","['Distortion', 'rt_drv'], ['Hyper', 'rt_hyp']")
rep("['EQ', 'Distortion', 'DSP chain',","['EQ', 'Distortion', 'Hyper', 'DSP chain',")
rep("['Distortion', 'drv']","['Distortion', 'drv'], ['Hyper', 'hyp']")
rep("fx('Distortion', 'drv')","fx('Distortion', 'drv'), fx('Hyper', 'hyp')")
rep("rt_drv: 'Fuentes que pasan por Distortion / Hyper.'","rt_drv: 'Fuentes que pasan por la Distortion.', rt_hyp: 'Fuentes que pasan por Hyper / Dimension.'")
rep("fon_drv: n('drive', 0) > 1e-4 || n('hymix', 0) > 0 || n('hydmix', 0) > 0,","fon_drv: n('drive', 0) > 1e-4, fon_hyp: n('hymix', 0) > 0 || n('hydmix', 0) > 0,")
rep("for (const k of ['fon_eq', 'fon_drv', 'fon_vow',","for (const k of ['fon_eq', 'fon_drv', 'fon_hyp', 'fon_vow',")
s=s.replace("hymix: 'Hyper mix',","hymix: 'Mix',")
# ---- MIXER: faders POST
rep("const SYN = [['l_pad', 'Pad', 0], ['l_gr', 'Grains 1', 1], ['g2level', 'Grains 2', 2], ['g3level', 'Grains 3', 3], ['gg_out', 'G-Glitch', 4], ['ar_lvl', 'Arp', 5], ['ch_lvl', 'Chops', 6], ['vx_lvl', 'Vocoder', 7], ['l_dly', 'Delay', 8], ['l_verb', 'Reverb', 9], ['l_pdly', 'Pitch dly', -1], ['master', 'Synth out', 10]]",
    "const SYN = [['mx_pad', 'Pad', 0], ['mx_g1', 'Grains 1', 1], ['mx_g2', 'Grains 2', 2], ['mx_g3', 'Grains 3', 3], ['mx_gg', 'G-Glitch', 4], ['mx_ar', 'Arp', 5], ['mx_ch', 'Chops', 6], ['mx_vx', 'Vocoder', 7], ['mx_dly', 'Delay', 8], ['mx_vrb', 'Reverb', 9], ['mx_pdl', 'Pitch dly', -1], ['master', 'Synth out', 10]]")
rep("() => kit()[t] ? kit()[t].k[GDKI.lvl] : 0, v => { const kk = kit()[t]; if (!kk) return; kk.k[GDKI.lvl] = v; clearTimeout(tm); tm = setTimeout(() => { drMsg({ t: 'gdk', a: gdFlatKit() }); try { gdRefresh(); } catch (e) {} }, 30); }, 0, 2)",
    "() => g0('mx_d' + (t + 1)), v => s0('mx_d' + (t + 1), v), 0, 4)")
rep("const dr = grp('DRUMS', 10);","const dr = grp('DRUMS', 9);")
rep("    if (window.drSub && typeof SBK !== 'undefined') { const li = SBK.findIndex(d => d[0] === 'lvl'); dr.appendChild(strip('SUB', '#9b59d0', 22, () => window.drSub().q[li], v => { const b = window.drSub(); b.q[li] = v; drMsg(window.drSubMsg()); }, 0, 1.5)); }\n"
    "    if (I.dr_lvl !== undefined) { const d = PD[I.dr_lvl]; dr.appendChild(strip('Drums bus', '#e0a030', 19, () => g0('dr_lvl'), v => s0('dr_lvl', v), d[2], d[3])); }",
    "    dr.appendChild(strip('Drums bus', '#e0a030', 19, () => g0('mx_db'), v => s0('mx_db', v), 0, 4));\n"
    "    /* SUB: canal propio (no pasa por el bus de batería), junto al master */")
rep("hd.appendChild(mk('span', 'mxhint', 'Peak meters after each fader · red = over 0 dB · double-click a fader = 0 dB · M = mute'));",
    "hd.appendChild(mk('span', 'mxhint', 'Faders are post: they act at the very end, after effects, sends and sidechains (they do not change the levels in each panel nor what the sidechains hear) · peak meters after each fader · double-click = 0 dB · M = mute'));")
rep("const ms = grp('MASTER', 1.3); ms.appendChild(strip('Master',","const ms = grp('SUB · MASTER', 2.3); ms.appendChild(strip('SUB', '#9b59d0', 22, () => g0('mx_sb'), v => s0('mx_sb', v), 0, 4)); ms.appendChild(strip('Master',")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
