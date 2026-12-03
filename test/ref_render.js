// Render de referencia (motor de la web) para cada escenario de scen.json -> out/<name>.f32 (L,R entrelazados)
const { F } = require('../tools/ref.js')(48000), fs = require('fs');
const S = JSON.parse(fs.readFileSync(__dirname + '/scen.json', 'utf8')); fs.mkdirSync(__dirname + '/out', { recursive: true });
for (const s of S) { const e = new F.Engine(48000); for (const k in s.p) e.setParam(F.I[k], s.p[k]); for (const m of (s.msg || [])) F.applyMsg(e, m);
  const N = Math.round(s.secs * 48000 / 128), L = new Float32Array(128), R = new Float32Array(128), o = new Float32Array(N * 256);
  for (let b = 0; b < N; b++) { for (const v of s.ev) if (v[0] === b) { if (v[1] === 'on') e.noteOn(v[2], v[3]); else if (v[1] === 'off') e.noteOff(v[2]); }
    e.process(L, R, 128); for (let i = 0; i < 128; i++) { o[b * 256 + 2 * i] = L[i]; o[b * 256 + 2 * i + 1] = R[i]; } }
  fs.writeFileSync(__dirname + '/out/' + s.name + '.js.f32', Buffer.from(o.buffer)); let pk = 0; for (const x of o) pk = Math.max(pk, Math.abs(x)); console.log(s.name, 'peak', pk.toFixed(4)); }
