const { chromium } = require('/opt/npm-tools/node_modules/playwright');
(async () => {
  const b = await chromium.launch({ executablePath: '/usr/bin/google-chrome', args: ['--no-sandbox'] });
  const p = await b.newPage({ viewport: { width: 1320, height: 820 } }); const errs = [];
  p.on('pageerror', e => errs.push('PAGEERR ' + e.message)); p.on('console', m => { if (m.type() === 'error') errs.push('CONSOLE ' + m.text()); });
  await p.addInitScript(() => { const L = {}; window.__calls = {}; window.__JUCE__ = { backend: { addEventListener: (n, f) => { (L[n] = L[n] || []).push(f); }, emitEvent: (n, d) => { if (n !== '__juce__invoke') return; window.__calls[d.name] = (window.__calls[d.name] || 0) + 1; if (d.name === 'mg_msg') { const m = JSON.parse(d.params[0]); window.__last = m.t; if (m.t === 'batch') window.__batch = m.a.map(x => x.t).join(','); }
      const res = d.name === 'mg_state' ? { p: null, x: '', sr: 44100, files: [] } : null; setTimeout(() => (L['__juce__complete'] || []).forEach(f => f({ promiseId: d.resultId, result: res })), 1); }, fire: (n, d) => (L[n] || []).forEach(f => f(d)) } }; });
  await p.goto('file://' + process.argv[2]); await p.waitForTimeout(900);
  await p.evaluate(() => { const t = new Array(2243).fill(0); t[1] = 0.3; t[3] = 128; t[2] = 9.5; for (let i = 0; i < 512; i++) t[16 + 45 + 20 + 896 + i] = Math.sin(i / 9) * 0.5; window.__JUCE__.backend.fire('tele', t); window.__JUCE__.backend.fire('params', [[11, 0.9], [0, 0]]); });
  await p.keyboard.press('a'); await p.waitForTimeout(500);
  console.log(await p.evaluate(() => JSON.stringify(window.__calls) + ' batch=' + (window.__batch || '').slice(0, 90) + ' clock=' + document.querySelector('#clock').textContent + ' webonlyVisible=' + getComputedStyle(document.querySelector('#go')).display));
  await p.screenshot({ path: __dirname + '/plug.png' }); console.log(errs.length ? errs.join('\n') : 'sin errores'); await b.close();
})();
