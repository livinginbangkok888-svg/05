import sys
p=sys.argv[1]; s=open(p,encoding='utf-8').read()
def rep(old,new,cnt=1):
    global s
    c=s.count(old); assert c==cnt,('count',c,old[:100]); s=s.replace(old,new)
rep("'Drive': 'fon_drv'","'Distortion': 'fon_drv'")
rep("const DEF = { 'Drive': [['drive', 0.3]]","const DEF = { 'Distortion': [['drive', 0.3]]")
rep("drUpd.push(perTrk('Drive', 'rt_drv',","drUpd.push(perTrk('Distortion', 'rt_drv',")
rep("['Drive', 'rt_drv']","['Distortion', 'rt_drv']")
rep("['EQ', 'Drive', 'DSP chain',","['EQ', 'Distortion', 'DSP chain',")
rep("['Drive', 'drv']","['Distortion', 'drv']")
rep("fx('Drive', 'drv')","fx('Distortion', 'drv')")
rep("rt_drv: 'Fuentes que pasan por el Drive.'","rt_drv: 'Fuentes que pasan por Distortion / Hyper.'")
rep("fon_drv: n('drive', 0) > 1e-4,","fon_drv: n('drive', 0) > 1e-4 || n('hymix', 0) > 0 || n('hydmix', 0) > 0,")
rep("    mk('Drive', ['drive']); mk('Ensemble', ['chorus']);",
    "    Object.assign(SHORT, { drive: 'Drive', dsmode: 'Mode', dsmix: 'Mix', dspf: 'Filter', dsft: 'Type', dsff: 'Freq', dsfq: 'Q', hymix: 'Hyper mix', hyrate: 'Rate', hydet: 'Detune', hyuni: 'Unison', hysize: 'Dim size', hydmix: 'Dim mix' });\n"
    "    { const b = card('fxs', 'Distortion', 4); b.appendChild(el('div', 'gqlt', 'Distortion · 15 modes, filter pre / post')); b.appendChild(krow(['drive', 'dsmode', 'dsmix', 'dspf', 'dsft', 'dsff', 'dsfq'].map(take), 'k4'));\n"
    "      b.appendChild(el('div', 'gqlt', 'Hyper / Dimension')); b.appendChild(krow(['hymix', 'hyrate', 'hydet', 'hyuni', 'hysize', 'hydmix'].map(take), 'k4')); }\n"
    "    mk('Ensemble', ['chorus']);")
import re
m=re.search(r"const SHORT = \{", s); assert m
s=s[:m.end()]+" drive: 'Drive', dsmode: 'Mode', dsmix: 'Mix', dspf: 'Filter', dsft: 'Type', dsff: 'Freq', dsfq: 'Q', hymix: 'Hyper mix', hyrate: 'Rate', hydet: 'Detune', hyuni: 'Unison', hysize: 'Dim size', hydmix: 'Dim mix',"+s[m.end():]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
