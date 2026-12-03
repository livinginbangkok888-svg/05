const { chromium } = require('/opt/npm-tools/node_modules/playwright');
(async () => {
  const b = await chromium.launch({ executablePath: '/usr/bin/google-chrome', args: ['--autoplay-policy=no-user-gesture-required', '--no-sandbox'] });
  const p = await b.newPage({ viewport: { width: 1360, height: 820 } }); const errs = [];
  p.on('pageerror', e => errs.push('PAGEERR ' + e.message)); p.on('console', m => { if (m.type() === 'error') errs.push('CONSOLE ' + m.text()); });
  await p.goto('file://' + process.argv[2]); await p.waitForTimeout(600);
  await p.screenshot({ path: __dirname + '/s1.png' });
  await p.click('#go'); await p.waitForTimeout(500);
  await p.keyboard.down('a'); await p.keyboard.down('d'); await p.keyboard.down('g'); await p.waitForTimeout(1500);
  const lvl = await p.evaluate(() => document.querySelector('#meter i').style.width + ' | ' + document.querySelector('#clock').textContent);
  await p.screenshot({ path: __dirname + '/s2.png' }); await p.keyboard.up('a'); await p.keyboard.up('d'); await p.keyboard.up('g');
  const tabs = await p.$$('#tabs button'); let i = 3;
  for (const t of tabs.slice(1)) { await t.click(); await p.evaluate(() => document.querySelectorAll('.page.on details').forEach(d => d.open = true)); await p.waitForTimeout(400); await p.screenshot({ path: __dirname + '/s' + (i++) + '.png' }); }
  console.log('level:', lvl); console.log(errs.length ? errs.join('\n') : 'sin errores'); await b.close();
})();
