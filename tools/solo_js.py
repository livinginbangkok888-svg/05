# Solo separado: 9 = solo Chord grains, 10 = solo Trigger clock / Glitch machine (5 = todo el G-Glitch)
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n,c=1):
    global s
    k=s.count(o); assert k==c,(k,o[:90]); s=s.replace(o,n)
rep("PD.push(['solo', 'SOLO', 0, 8, 0, ['OFF', 'PAD', 'GRAINS 1', 'GRAINS 2', 'GRAINS 3', 'G-GLITCH', 'ARP', 'CHOPS', 'VOCODER'], '', 'MASTER'],",
    "PD.push(['solo', 'SOLO', 0, 10, 0, ['OFF', 'PAD', 'GRAINS 1', 'GRAINS 2', 'GRAINS 3', 'G-GLITCH', 'ARP', 'CHOPS', 'VOCODER', 'CHORD GRAINS', 'GLITCH MACHINE'], '', 'MASTER'],")
rep("so = clamp(P[I.solo] | 0, 0, 8),","so = (P[I.solo] | 0) > 8 ? 5 : clamp(P[I.solo] | 0, 0, 8),")
rep("ggGm = S[I.gg_gmix], ggXm = S[I.gg_xmix],","ggGm = S[I.gg_gmix] * ((P[I.solo] | 0) === 10 ? 0 : 1), ggXm = S[I.gg_xmix] * ((P[I.solo] | 0) === 9 ? 0 : 1),")
rep("['ggl', 'G-Glitch', 5], ['ggl', 'Trigger clock', 5], ['ggl', 'Chord grains', 5],","['ggl', 'G-Glitch', 5], ['ggl', 'Trigger clock', 10], ['ggl', 'Chord grains', 9], ['ggl', 'Glitch machine', 10],")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
