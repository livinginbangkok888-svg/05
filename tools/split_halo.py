# Parte haloBlock (motor web) en métodos más pequeños para que Chrome pueda optimizarla con TurboFan. Mismas operaciones, mismo orden.
import sys
p_in,p_out=sys.argv[1],sys.argv[2]
s=open(p_in,encoding='utf-8').read()
def cut(old):
    global s
    assert s.count(old)==1,('count',s.count(old),old[:80])
def rep(old,new):
    global s
    cut(old); s=s.replace(old,new)
E=open('/tmp/engine_ref_before.js').read().split('\n')
L=lambda a,b: '\n'.join(E[a-1:b])
spec=L(3443,3445)            # escaneo espectral
fl=E[3477-1]                  # longitudes de la reverb
spq=E[3507-1]                 # coeficientes del escáner
binL=L(3480,3483)
fqL=E[3464-1]
methods=[]
# 1 espectral
rep(spec+'\n','    this.hbSpec(dt);\n')
methods.append('  hbSpec(dt) { const P = this.P, S = this.S;\n'+spec+' }')
# 2 fq
i=fqL.index('fq = (q, n_, k) => {'); body=fqL[i+len('fq = (q, n_, k) => {'):]
assert body.endswith(' };')
body=body[:-3]
rep(fqL+'\n', fqL[:i].rstrip().rstrip(',')+';\n')
rep("    fq(qE, 'ott', 0); fq(qG, 'otg', 1); fq(qH, 'ot2', 2); fq(qJ, 'ot3', 3);","    this.hbFq(qE, 'ott', 0); this.hbFq(qG, 'otg', 1); this.hbFq(qH, 'ot2', 2); this.hbFq(qJ, 'ot3', 3);")
methods.append('  hbFq(q, n_, k) { const P = this.P, S = this.S;'+body+' }')
# 3 reverb
rep(fl+'\n','    this.hbFl(N, vsize, frz);\n')
methods.append('  hbFl(N, vsize, frz) { const S = this.S, sr = this.sr, fl = this.flen, fg = this.fg, l0 = this.l0, l1 = this.l1, lmA = this.lm;\n'+fl+' }')
# 4 bin
first="    const BN = this.bin; "
assert binL.startswith(first)
rep(binL+'\n', first+'this.hbBin(N);\n')
methods.append('  hbBin(N) { const P = this.P, S = this.S, BN = this.bin;\n    '+binL[len(first):]+' }')
# 5 spQ
rep(spq+'\n','    if (spQ !== this.spQ) this.hbSpQ(spQ);\n')
methods.append('  hbSpQ(spQ) { const sr = this.sr;\n'+spq+' }')
# insertar métodos antes de haloBlock
rep('  haloBlock(L, R, N) { const EX = this.ext || null;','\n'.join(methods)+'\n  haloBlock(L, R, N) { const EX = this.ext || null;')
open(p_out,'w',encoding='utf-8').write(s); print('ok')
