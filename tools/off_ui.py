# Un efecto apagado nunca tiene fuentes marcadas; marcar una fuente de un efecto apagado lo enciende
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n,c=1):
    global s
    assert s.count(o)==c,(s.count(o),o[:90]); s=s.replace(o,n)
rep("if (o.on) { c.classList.add('hason'); const onId = o.on; c.addEventListener('pointerdown', () => { if (P[onId] >= 1) return;",
    "if (o.on) { c.classList.add('hason'); c.dataset.on = o.on; const onId = o.on; c.addEventListener('pointerdown', ev => { if (P[onId] >= 1 || ev.target.closest('.rtrow, .rtb2')) return;")
rep("if (onIds) p.classList.toggle('soff', !(P[onIds[j]] >= 1)); });","if (onIds) { p.dataset.on = onIds[j]; p.classList.toggle('soff', !(P[onIds[j]] >= 1)); } });")
JS=r"""<script>(()=>{const R=()=>window.__rg;const own=b=>b.closest('.slp[data-on]')||b.closest('.card[data-on]');
const isOff=(g,id)=>!(g.P[id]>=1);
document.addEventListener('click',ev=>{const b=ev.target.closest('.rtrow .rbt, .rtb2 .rbt');if(!b||b.classList.contains('on')||b.classList.contains('lock'))return;const g=R();if(!g)return;const o=own(b);if(!o)return;const id=o.dataset.on;if(id&&isOff(g,id))g.setP(id,1);},true);
setInterval(()=>{const g=R();if(!g||!g.P)return;document.querySelectorAll('.card[data-on] .rbt.on').forEach(b=>{if(!b.closest('.rtrow, .rtb2'))return;const o=own(b);if(!o)return;const id=o.dataset.on;if(id&&isOff(g,id))b.click();});},250);})();</script>"""
i=s.rindex('</body>'); s=s[:i]+JS+s[i:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
