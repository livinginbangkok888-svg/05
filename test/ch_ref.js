const {F,X}=require('./load.js'); const fs=require('fs'); const I=F.I,sc=process.argv[2]|0,sr=48000,NP=F.NP;
const P=new Float64Array(NP); for(let i=0;i<NP;i++)P[i]=F.PD[i][4];
P[I.ch_on]=1;P[I.ch_rmode]=sc%5;P[I.ch_pick]=sc%5;P[I.ch_smode]=sc%3;P[I.ch_pmode]=sc%5;P[I.ch_oct]=sc%2;P[I.ch_rev]=0.3;P[I.ch_stut]=0.3;P[I.ch_var]=0.4;P[I.ch_evo]=sc%3;P[I.ch_seq]=sc>=10?1:0;P[I.ch_dens]=0.7;
for(let s=0;s<16;s++){const q=I.cq0+s*7;P[q]=s%6;P[q+1]=s%3?100:60;P[q+2]=s%16;P[q+3]=(s%5)-2;P[q+4]=s%3;P[q+5]=s%4;P[q+6]=s==5?1:0;}
const n=96000,L=new Float32Array(n),R=new Float32Array(n); for(let i=0;i<n;i++){const t=i/sr;L[i]=Math.sin(t*440*6.28)*Math.exp(-((i%12000)/3000));R[i]=Math.sin(t*330*6.28)*Math.exp(-((i%9000)/2000));}
const e={P,S:P,bpm:117,beat:0,chord:new Float64Array([57,60,64,67,0,0,0,0,0]),chordN:4};
const c=new X.Chops(sr); c.setSample(L,R,n); const N=128,out=[]; for(let b=0;b<1000;b++){c.block(e,N);for(let k=0;k<N;k++){c.step();out.push(c.oL,c.oR);} e.beat+=N*e.bpm/60/sr;}
fs.writeFileSync('/tmp/ch_'+sc+'.f64',Buffer.from(new Float64Array(out).buffer));
