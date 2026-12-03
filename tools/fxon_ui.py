# al ENCENDER un efecto a mano no se aplica a nada: el usuario elige en "Applies to" (sinte y batería)
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n):
    global s
    assert s.count(o)==1,(s.count(o),o[:80]); s=s.replace(o,n)
rep("const rb = [...c.querySelectorAll('.rtrow .rbt')]; if (rb.length && !rb.some(b => b.classList.contains('on'))) rb.forEach(b => b.click()); sync(); }, 0); }); } }","sync(); }, 0); }); } }")
rep("if (o.on) { c.classList.add('hason'); const onId = o.on; c.addEventListener('pointerdown', ev => {",
    "if (o.on) { c.classList.add('hason'); const onId = o.on; c.addEventListener('pointerdown', () => { if (P[onId] >= 1) return; const t0 = performance.now(), chk = () => { if (P[onId] >= 1) { c.querySelectorAll('.rtrow .rbt.on').forEach(b => b.click()); return; } if (performance.now() - t0 < 400) setTimeout(chk, 40); }; setTimeout(chk, 30); }, true); c.addEventListener('pointerdown', ev => {")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
