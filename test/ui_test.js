const { chromium } = require('/opt/npm-tools/node_modules/playwright');
(async () => {
  const b = await chromium.launch({ args: ['--no-sandbox', '--autoplay-policy=no-user-gesture-required'] });
  const ctx = await b.newContext({ viewport: { width: 1320, height: 820 } }); const p = await ctx.newPage();
  const errs = []; p.on('pageerror', e => errs.push('PAGEERR ' + e.message)); p.on('console', m => { if (m.type() === 'error') errs.push('CONSOLE ' + m.text()); });
  await p.goto('file:///home/claude/mg2/N00000-V02.html'); await p.waitForTimeout(800);
  await p.click('#go'); await p.waitForTimeout(500);
  await p.keyboard.down('a'); await p.keyboard.down('g'); await p.waitForTimeout(2500);
  console.log('meter', await p.$eval('#meter i', e => e.style.width), 'clock', await p.$eval('#clock', e => e.textContent));
  await p.screenshot({ path: '/tmp/t_play.png' });
  await p.keyboard.up('a'); await p.keyboard.up('g');
  // navegador de presets
  await p.click('#pname'); await p.waitForTimeout(300);
  console.log('folders', await p.$$eval('#brf button', bs => bs.map(b => b.textContent)));
  await p.screenshot({ path: '/tmp/t_browser.png' });
  const legacy = await p.$$('#brf button'); await legacy[legacy.length - 1].click(); await p.waitForTimeout(200);
  const items = await p.$$eval('#brl button', bs => bs.map(b => b.textContent)); console.log('legacy', items);
  await (await p.$$('#brl button'))[7].click(); await p.waitForTimeout(1500);
  console.log('name', await p.$eval('#pname', e => e.textContent), 'mode', await p.evaluate(() => document.body.dataset.mode));
  await p.keyboard.down('a'); await p.waitForTimeout(1500); await p.screenshot({ path: '/tmp/t_legacy.png' }); await p.keyboard.up('a');
  // factory wavetable
  const f2 = await p.$$('#brf button'); await f2[1].click(); await p.waitForTimeout(150); await (await p.$$('#brl button'))[2].click(); await p.waitForTimeout(1200);
  console.log('name', await p.$eval('#pname', e => e.textContent), 'mode', await p.evaluate(() => document.body.dataset.mode));
  // guardar usuario
  await p.fill('#svn', 'Mi prueba'); await p.click('#svg'); await p.waitForTimeout(300);
  console.log('ls', await p.evaluate(() => new Promise(r => { const o = indexedDB.open('n00000'); o.onsuccess = () => { const q = o.result.transaction('presets').objectStore('presets').getAllKeys(); q.onsuccess = () => r(q.result); }; }))); // los presets web viven en IndexedDB
  await p.click('#brx');
  // siguiente/anterior
  await p.click('#pnext'); await p.waitForTimeout(600); console.log('next ->', await p.$eval('#pname', e => e.textContent));
  // temas y pestaña synth con audio
  await p.click('#tabs .trow > button >> nth=0'); await p.click('#theme'); await p.keyboard.down('a'); await p.waitForTimeout(1500); await p.screenshot({ path: '/tmp/t_dark.png' }); await p.keyboard.up('a');
  console.log(errs.join('\n') || 'no errors');
  await b.close();
})();
