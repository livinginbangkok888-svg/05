# Kick: duración del CLICK SHARP (0 = como ahora, 1 = ~10x más largo)
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n):
    global s
    c=s.count(o); assert c>=1,o[:70]; s=s.replace(o,n); return c
print(rep("['csharp', 'CLICK SHARP', 0, 1, 0, 'l', '', ''],","['csharp', 'CLICK SHARP', 0, 1, 0, 'l', '', ''], ['cslen', 'SHARP LENGTH', 0, 1, 0, 'l', '', ''],"))
print(rep("v.cs = P[B + TI.csharp]; v.abt = 0;","v.cs = P[B + TI.csharp]; v.csd = 0.8 * (1 + 9 * P[B + TI.cslen]); v.abt = 0;"))
print(rep("s += d * v.cs * 6 * Math.exp(-tt / 0.8);","s += d * v.cs * 6 * Math.exp(-tt / v.csd);"))
print(rep("['Attack boost', ['abst', 'alen', 'bvol', 'csharp']]","['Attack boost', ['abst', 'alen', 'bvol', 'csharp', 'cslen']]"))
print(rep("if (k === 'alen') return !(gv('abst') > 0) && gv('tatk') === 0;","if (k === 'alen') return !(gv('abst') > 0) && gv('tatk') === 0; if (k === 'cslen') return !(gv('csharp') > 0);"))
open(sys.argv[2],'w',encoding='utf-8').write(s)
