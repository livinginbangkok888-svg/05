const { chromium } = require('/opt/npm-tools/node_modules/playwright');
(async () => { const b = await chromium.launch({ args: ['--no-sandbox'] }); const p = await b.newPage({ viewport: { width: 1320, height: 820 } }); const errs = []; p.on('pageerror', e => errs.push(e.message));
  await p.goto('file:///home/claude/mg2/N00000-V02.html'); await p.waitForTimeout(700); await p.addStyleTag({content:'#croot,#ctype,#cinv,#cvoic,#creg,#cbass,#scl,#deg,#refs,#slots,#saveslot{display:inline-block!important} #chords .cc{display:flex!important}'});
  console.log(await p.$$eval('#ctype optgroup', g => g.map(x => x.label + ':' + x.children.length)));
  await p.selectOption('#croot', '0'); await p.selectOption('#scl', '0'); await p.selectOption('#deg', '1'); await p.waitForTimeout(200);
  console.log(await p.$eval('#chordtxt', e => e.textContent)); await p.selectOption('#cinv', '1'); console.log(await p.$eval('#chordtxt', e => e.textContent));
  await p.screenshot({ path: '/tmp/t_chord.png', clip: { x: 0, y: 690, width: 1320, height: 130 } }); console.log(errs.join() || 'no errors'); await b.close(); })();
