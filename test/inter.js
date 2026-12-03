const { chromium } = require('/opt/npm-tools/node_modules/playwright'); const fs = require('fs');
(async () => {
  const b = await chromium.launch({ executablePath: '/usr/bin/google-chrome', args: ['--autoplay-policy=no-user-gesture-required', '--no-sandbox'] });
  const p = await b.newPage({ viewport: { width: 1360, height: 900 }, acceptDownloads: true }); const errs = [];
  p.on('pageerror', e => errs.push('PAGEERR ' + e.message)); p.on('console', m => { if (m.type() === 'error') errs.push('CONSOLE ' + m.text()); });
  await p.goto('file://' + process.argv[2]); await p.waitForTimeout(500); await p.click('#go'); await p.waitForTimeout(300);
  await p.click('#usegen'); await p.waitForTimeout(300);
  await p.selectOption('#scenes', 'XBOW'); await p.click('#mut');
  await p.evaluate(() => { document.querySelectorAll('details').forEach(d => d.open = true); });
  const k = await p.$('.k[aria-label="1 FOLD"]'); await k.click({ button: 'right' }); await p.click('#pop .k[aria-label="ENABLE"]'); await p.waitForTimeout(200);
  // modo drone + notas independientes + sampler generado
  for (const [lab, n] of [['NOTES', 2], ['INDEPENDENT NOTES', 1]]) for (let i = 0; i < n; i++) await p.click(`.k[aria-label="${lab}"]`);
  await p.keyboard.press('3'); await p.waitForTimeout(1200);
  const [dl] = await Promise.all([p.waitForEvent('download'), p.click('#save')]); const path = __dirname + '/preset.json'; await dl.saveAs(path);
  const st = JSON.parse(fs.readFileSync(path, 'utf8')); console.log('preset', (fs.statSync(path).size / 1024 | 0) + ' KB', 'play=' + st.p.play, 'scene=' + st.x.scene, 'plfo=' + JSON.stringify(st.x.plfo), 'src=' + st.x.src);
  await p.selectOption('#scenes', 'DUB'); await p.setInputFiles('#load', path); await p.waitForTimeout(800);
  console.log(await p.evaluate(() => 'tras cargar: escena=' + document.querySelector('#scenes').value + ' notes=' + document.querySelector('.k[aria-label="NOTES"] span').textContent + ' meter=' + document.querySelector('#meter i').style.width + ' help=' + document.querySelector('#help').textContent));
  await p.screenshot({ path: __dirname + '/inter.png' }); console.log(errs.length ? errs.join('\n') : 'sin errores'); await b.close();
})();
