# web: siempre en DRONE al abrir y al cargar cualquier preset (el VST se queda como está)
import sys
s=open(sys.argv[1],encoding='utf-8').read()
o="refreshAll(); refreshChord(true); showOct(); }"
assert s.count(o)==1
s=s.replace(o,"if (!PLUG && 'play' in P) setP('play', 0); refreshAll(); refreshChord(true); showOct(); }")
i=s.rindex('</body>')
s=s[:i]+"<script>(()=>{const go=()=>{try{if(window.__JUCE__&&window.__JUCE__.backend)return;const g=window.__rg;if(g&&g.P&&g.P.play!==0)g.setP('play',0);}catch(e){}};addEventListener('load',()=>{go();setTimeout(go,300);});})();</script>"+s[i:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
