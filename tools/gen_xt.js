// Genera plugin/Source/engine/XtParams.h con la tabla de parámetros del motor Xenotron (XT) de la web.
const fs = require('fs'), path = require('path');
globalThis.sampleRate = 48000; globalThis.AudioWorkletProcessor = class {}; globalThis.registerProcessor = () => {};
let src = fs.readFileSync(path.join(__dirname, 'engine_ref.js'), 'utf8'); src = src.slice(0, src.indexOf('const F=('));
src = src.replace(/return \{([^}]*)\};\s*\}\)\(\);\s*$/, (m, a) => 'return {' + a + ', __TD: TD, __GD: GD, NG, TPN, NR, NX, FXW, NLK, SF, QN, QF, NV, KB, NSTEP, NSEC, NW, CNE, CMSR};})();');
(0, eval)(src); const X = globalThis.__XF;
if (!X.__TD) throw new Error('export failed');
const kind = d => Array.isArray(d[5]) ? 'c' : d[5];
let o = '// Generado por tools/gen_xt.js desde el motor de la web (Xenotron). No editar.\n#pragma once\nnamespace xt {\n';
o += 'struct XDef { const char* id; double min, max, def; char kind; };\n';
o += `static const int NG = ${X.NG}, TPN = ${X.TPN}, NP = ${X.PD.length}, NT = ${X.NT}, NR = ${X.NR}, NX = ${X.NX}, FXW = ${X.FXW}, NLK = ${X.NLK}, SF = ${X.SF}, QN = ${X.QN}, QF = ${X.QF}, NV = ${X.NV}, KB = ${X.KB}, NSTEP = ${X.NSTEP}, NSEC = ${X.NSEC}, NW = ${X.NW}, CNE = ${X.CNE}, CMSR = ${X.CMSR};\n`;
const san = s => /^(do|if|for|int|char|on|and|or|not|xor|auto|new|delete)$/.test(s) ? s + '_' : s;
o += 'namespace XI { enum : int { ' + X.__GD.map(d => san(d[0])).join(', ') + ' }; }\n';
o += 'namespace TI { enum : int { ' + X.__TD.map(d => san(d[0])).join(', ') + ' }; }\n';
o += 'static const XDef PD[NP] = {\n' + X.PD.map(d => `  { "${d[0]}", ${d[2]}, ${d[3]}, ${d[4]}, '${kind(d)}' }`).join(',\n') + '\n};\n';
o += 'static const unsigned char TRND[TPN] = { ' + X.__TD.map(d => (Array.isArray(d[5]) || d[5] === 'i') ? 1 : 0).join(', ') + ' };\n';
o += '}\n';
fs.writeFileSync(path.join(__dirname, '../plugin/Source/engine/XtParams.h'), o);
console.log('XT params', X.PD.length, 'NG', X.NG, 'TPN', X.TPN);
