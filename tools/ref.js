// Carga el motor de referencia (el mismo código que corre la web en su AudioWorklet) en Node.
const fs = require('fs'), path = require('path');
module.exports = function load(sr = 48000) {
  globalThis.sampleRate = sr;
  globalThis.AudioWorkletProcessor = class { constructor() { this.port = { postMessage() {}, onmessage: null }; } };
  globalThis.registerProcessor = (n, c) => { globalThis.__MGC = c; };
  (0, eval)(fs.readFileSync(path.join(__dirname, 'engine_ref.js'), 'utf8') + ';globalThis.__F=F;');
  return { F: globalThis.__F, XF: globalThis.__XF, MG: globalThis.__MGC };
};
