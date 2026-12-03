const { chromium } = require('/opt/npm-tools/node_modules/playwright');
(async () => {
  const b = await chromium.launch({ args: ['--no-sandbox', '--autoplay-policy=no-user-gesture-required'] });
  const p = await b.newPage({ viewport: { width: 1320, height: 820 } });
  const errs = []; p.on('pageerror', e => errs.push('PAGEERR ' + e.message)); p.on('console', m => { if (m.type() === 'error') errs.push('CONSOLE ' + m.text()); });
  await p.goto('file:///home/claude/mg2/N00000-V02.html'); await p.waitForTimeout(1200);
  const tabs = ['syn', 'gra', 'fxs', 'mod', 'spc'];
  for (let i = 0; i < 5; i++) { await p.click('#tabs button:nth-child(' + (i + 1) + ')'); await p.waitForTimeout(500); await p.screenshot({ path: '/tmp/shot_' + tabs[i] + '.png' }); }
  console.log(errs.join('\n') || 'no errors');
  await b.close();
})();
