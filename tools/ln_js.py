# Synth 2/3: los golpes de batería también llegan al sidechain de cada línea; medidores por línea para el mixer
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n,c=1):
    global s
    assert s.count(o)==c,(s.count(o),o[:90]); s=s.replace(o,n)
rep("if (!this.sub) this.dsBlock(N); this.megaBlock(N);","if (!this.sub || !this.dfx) this.dsBlock(N); this.megaBlock(N);")
rep("dsHit(t, o, vel) { if (t < 0 || t > 7) return;","dsHit(t, o, vel) { if (t < 0 || t > 7) return; if (!this.sub) { const g = this.dsLg || (this.dsLg = []); if (g.length < 96) g.push(t, o, vel); }")
old="for(let k=1;k<this.nl;k++){this.E[k].process(this.tl,this.tR2,n);if(E0.P[F.I.dr_solo]>=1)continue;for(let j=0;j<n;j++){L[j]+=this.tl[j];R[j]+=this.tR2[j]}}"
new=("const LG=E0.dsLg,ML=this.mL||(this.mL=[0,0,0]);for(let k=1;k<this.nl;k++){const Ek=this.E[k];Ek.process(this.tl,this.tR2,n);{let m=ML[k];for(let j=0;j<n;j++){const a=Math.abs(this.tl[j]),b=Math.abs(this.tR2[j]);if(a>m)m=a;if(b>m)m=b}ML[k]=m}"
     "if(LG)for(let i=0;i<LG.length;i+=3)Ek.dsHit(LG[i],LG[i+1]-n,LG[i+2]);if(E0.dsSig&&Ek.dsSig){Ek.dsEnvB.set(E0.dsEnvB);Ek.dsEz=0}"
     "if(E0.P[F.I.dr_solo]>=1)continue;for(let j=0;j<n;j++){L[j]+=this.tl[j];R[j]+=this.tR2[j]}}if(LG)LG.length=0;")
if old in s: rep(old,new)
old2="const z=new Float32Array(24),A=E0.mtr,D=E0.mtrD,g=E0.mtrG||1;"
if old2 in s:
    rep(old2,"const z=new Float32Array(46),A=E0.mtr,D=E0.mtrD,g=E0.mtrG||1;{const ML=this.mL||(this.mL=[0,0,0]);for(let k=1;k<3;k++){const Ek=this.E[k],b=24+(k-1)*11;if(Ek&&k<this.nl){const A2=Ek.mtr,g2=Ek.mtrG||1;if(A2){for(let i=0;i<10;i++)z[b+i]=A2[i]*g2;A2.fill(0)}z[b+10]=ML[k]}ML[k]=0}}")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
