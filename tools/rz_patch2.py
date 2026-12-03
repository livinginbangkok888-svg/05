# SUB Reese v2: filas = notas del acorde (como el Arp), tramos ligados sin reataque, UI nueva del piano roll
import sys
p_in,p_out=sys.argv[1],sys.argv[2]
s=open(p_in,encoding='utf-8').read()
def rep(old,new,cnt=1):
    global s
    c=s.count(old); assert c==cnt,('count',c,old[:90]); s=s.replace(old,new)
# lib: tie
rep("  allOff(){this.held=[];for(const v of this.voices)if(v.act)v.release();}",
    "  tie(n){const v=this.voices[0];if(!v.act||!v.gate){this.noteOn(n,.9);return;}this.held=[n];v.start(n,v.vel,true,false);this.lead=v;}\n  allOff(){this.held=[];for(const v of this.voices)if(v.act)v.release();}")
# motor
rep("clamp(x[2] | 0, 0, 127), clamp(x[3] === undefined ? 0.9 : +x[3] || 0, 0, 1)]); } this.rzEv = o; this.rzLen = clamp(m.len | 0, 1, 64); }",
    "clamp(x[2] | 0, 0, 31), clamp(x[3] === undefined ? 0.9 : +x[3] || 0, 0, 1)]); } this.rzEv = o; this.rzLen = clamp(m.len | 0, 1, 64); this.rzOct = clamp(m.oct | 0, -2, 3); }\n"
    "  rzNote(e, r) { const B = this.rzB || (this.rzB = new Float64Array(16)); let nb = this.rzNb | 0; /* escalera del acorde que suena (como el Melody del Arp), bajada al registro de sub */\n"
    "    if (e.chordN >= 1) { let lo = 1e9; for (let q = 0; q < e.chordN; q++) if (e.chord[q] < lo) lo = e.chord[q]; nb = 0; for (let q = 0; q < e.chordN && nb < 16; q++) { const x = lo + (((e.chord[q] - lo) % 12) + 12) % 12; let dup = false; for (let j = 0; j < nb; j++) if (B[j] === x) dup = true; if (!dup) B[nb++] = x; }\n"
    "      for (let q = 1; q < nb; q++) { const x = B[q]; let j = q - 1; while (j >= 0 && B[j] > x) { B[j + 1] = B[j]; j--; } B[j + 1] = x; } this.rzNb = nb; }\n"
    "    if (nb < 1) { B[0] = 33; nb = 1; } const sh = 24 + (((B[0] - 24) % 12) + 12) % 12 - B[0]; return B[r % nb] + sh + 12 * Math.floor(r / nb) + 12 * (this.rzOct | 0); }")
rep("    const x = E[best], n = x[2], st = bd === 0 && !(x[1] >= L && this.rzCe === best && c === n); this.rzA = 1;\n"
    "    if (c === n && !st) { this.rzCe = best; return; } if (c === n)",
    "    const x = E[best], n = this.rzNote(e, x[2]), st = bd === 0 && !(x[1] >= L && this.rzCe === best); this.rzA = 1;\n"
    "    if (!st && this.rzCe === best && c >= 0) { if (n !== c) { Q.push([o, 2, n, x[3]]); this.rzCur = n; } return; } /* tramo ligado: si cambia el acorde, la nota se desliza sin reataque */ if (c === n)")
rep("const x = q.shift(); if (x[1]) z.noteOn(x[2], x[3]); else z.noteOff(x[2]); }","const x = q.shift(); if (x[1] === 1) z.noteOn(x[2], x[3]); else if (x[1] === 2) z.tie(x[2]); else z.noteOff(x[2]); }")
# UI: sustituir el bloque entero
a=s.index('/* ===== SUB · modo Reese: el motor Reese'); b=s.index('show(window.rzTab | 0); };',a)+len('show(window.rzTab | 0); };')
import json
PR=json.load(open('/home/claude/rz/presets.json'))
UI=open('/home/claude/rz/rz_ui.js').read().replace('__RZPRESETS__',json.dumps(PR,ensure_ascii=False,separators=(',',':'))).strip()
assert UI.startswith('/* ===== SUB · modo Reese: el motor Reese')
s=s[:a]+UI+s[b:]
open(p_out,'w',encoding='utf-8').write(s); print('ok',len(s))
