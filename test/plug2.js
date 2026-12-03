const { chromium } = require('/opt/npm-tools/node_modules/playwright');
(async () => {
  const b = await chromium.launch({ args: ['--no-sandbox'] });
  const p = await b.newPage({ viewport: { width: 1320, height: 820 } }); const errs = [];
  p.on('pageerror', e => errs.push('PAGEERR ' + e.message)); p.on('console', m => { if (m.type() === 'error') errs.push('CONSOLE ' + m.text()); });
  await p.addInitScript(() => { const L = {}; window.__calls = {}; window.__fs = {}; window.__msgs = [];
    window.__JUCE__ = { backend: { addEventListener: (n, f) => { (L[n] = L[n] || []).push(f); }, emitEvent: (n, d) => { if (n !== '__juce__invoke') return; window.__calls[d.name] = (window.__calls[d.name] || 0) + 1;
      let res = null; if (d.name === 'mg_msg') { const m = JSON.parse(d.params[0]); window.__msgs.push(m.t === 'batch' ? 'batch:' + m.a.map(x => x.t).join(',') : m.t + (m.t === 'wt' ? ':' + m.nf + ':' + m.h.length : '')); }
      if (d.name === 'mg_state') res = { p: null, x: '', sr: 44100, files: [] }; if (d.name === 'mg_preset_list') res = Object.keys(window.__fs); if (d.name === 'mg_preset_read') res = window.__fs[d.params[0]] || null; if (d.name === 'mg_preset_write') { window.__fs[d.params[0]] = d.params[1]; res = true; } if (d.name === 'mg_preset_delete') { delete window.__fs[d.params[0]]; res = true; }
      setTimeout(() => (L['__juce__complete'] || []).forEach(f => f({ promiseId: d.resultId, result: res })), 1); }, fire: (n, d) => (L[n] || []).forEach(f => f(d)) } }; });
  await p.goto('file:///home/claude/mg2/plugin/Resources/index.html'); await p.waitForTimeout(1000);
  console.log('webonly hidden:', await p.evaluate(() => getComputedStyle(document.querySelector('#go')).display));
  console.log('init msgs:', await p.evaluate(() => window.__msgs.filter(m => m.startsWith('wt') || m.startsWith('batch')).map(m => m.slice(0, 200))));
  await p.click('#pname'); await p.waitForTimeout(200); await p.fill('#svn', 'Plug test'); await p.click('#svg'); await p.waitForTimeout(400);
  console.log('fs keys:', await p.evaluate(() => Object.keys(window.__fs)), 'size', await p.evaluate(() => Object.values(window.__fs)[0].length));
  const st = await p.evaluate(() => { const j = JSON.parse(Object.values(window.__fs)[0]); return [j.format, j.name, Object.keys(j).join(',')]; }); console.log(st);
  await p.evaluate(() => { window.__msgs.length = 0; });
  // cargar otro y volver al guardado
  const bs = await p.$$('#brf button'); await bs[1].click(); await (await p.$$('#brl button'))[4].click(); await p.waitForTimeout(500);
  await p.evaluate(() => { window.__msgs.length = 0; }); 
  const bs2 = await p.$$('#brf button'); await bs2[bs2.length - 1].click(); await p.waitForTimeout(200);
  console.log('user list:', await p.$$eval('#brl button', b => b.map(x => x.textContent)));
  await (await p.$$('#brl button'))[0].click(); await p.waitForTimeout(800);
  console.log('after load:', await p.$eval('#pname', e => e.textContent), await p.evaluate(() => window.__msgs.slice(0, 6).map(m => m.slice(0, 120))));
  console.log(errs.join('\n') || 'no errors'); await b.close();
})();
