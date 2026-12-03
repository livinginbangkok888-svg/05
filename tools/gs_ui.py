import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n,c=1):
    global s
    assert s.count(o)==c,(s.count(o),o[:90]); s=s.replace(o,n)
rep("'pdpm', 'pdsm', 'spdl', 'pdvrb'","'pdpm', 'pdsm', 'pdgs', 'spdl', 'pdvrb'",4)
rep("pdsm: 'Smear',","pdsm: 'Smear', pdgs: 'Length',",2)
rep("dlysm: 'Smear',","dlysm: 'Smear', dlygs: 'Length',")
rep("krow(['dlypit', 'dlypm', 'dlysm'], 'k8')","krow(['dlypit', 'dlypm', 'dlysm', 'dlygs'], 'k8')")
rep("b.appendChild(el('div', 'sub', 'Pitch & smear')); b.appendChild(q([","b.appendChild(el('div', 'sub', 'Pitch, smear and length')); b.appendChild(q([")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
