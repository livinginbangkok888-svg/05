// Genera plugin/Source/Params.h a partir de la tabla de parámetros del motor de la web (tools/engine_ref.js): una sola fuente de verdad.
const { F } = require('./ref.js')(), fs = require('fs'), path = require('path');
const esc = s => String(s).replace(/\\/g, '\\\\').replace(/"/g, '\\"');
const RES = new Set(['auto', 'xor', 'and', 'or', 'not', 'int', 'char', 'long', 'short', 'float', 'double', 'default', 'delete', 'new', 'this', 'register']);
const cid = id => RES.has(id) ? id + '_' : id;
let o = '// GENERADO por tools/gen_params.js — no editar a mano.\n#pragma once\nnamespace mg {\nstruct ParamDef { const char* id; const char* label; double min, max, def; char kind; const char* unit; const char* group; const char* choices; };\n';
o += 'namespace I { enum { ' + F.PD.map(d => cid(d[0])).join(', ') + ', NP }; }\nstatic const int NP = I::NP;\nstatic const ParamDef PD[NP] = {\n';
for (const d of F.PD) { const ch = Array.isArray(d[5]); const num = v => (typeof v === 'number' ? (Number.isInteger(v) ? v + '.0' : String(v)) : '0.0'); o += `  { "${d[0]}", "${esc(d[1])}", ${num(d[2])}, ${num(d[3])}, ${num(d[4])}, '${ch ? 'c' : d[5]}', "${esc(d[6] || '')}", "${esc(d[7] || '')}", "${ch ? esc(d[5].join('|')) : ''}" },\n`; }
o += '};\nstatic const int ADI[' + F.ADST.length + '] = { ' + F.ADST.map(id => 'I::' + cid(id)).join(', ') + ' };\n';
o += 'static const int TELE_N = ' + F.TELE.N + ';\n'; for (const k in F.TELE) if (k !== 'N') o += `static const int TELE_${k} = ${F.TELE[k]};\n`;
o += '}\n';
fs.writeFileSync(path.join(__dirname, '../plugin/Source/Params.h'), o); console.log('Params.h:', F.NP, 'parámetros, tele', F.TELE.N);
