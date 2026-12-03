const {F,X}=require('./load.js'); const fs=require('fs'); const I=F.I,sc=process.argv[2]|0,sr=48000,NP=F.NP,NM=F.NM,TN=F.TN;
const P=new Float64Array(NP); for(let i=0;i<NP;i++)P[i]=F.PD[i][4];
P[I.ar_on]=1;P[I.ar_pat]=sc%13;P[I.ar_src]=sc%8;P[I.ar_rmode]=sc%4;P[I.ar_var]=0.5;P[I.ar_uni]=3;P[I.ar_ratp]=0.3;P[I.ar_omode]=sc%4;P[I.ar_oct]=2;P[I.ar_glide]=40;P[I.ar_glp]=0.5;P[I.ar_rcut]=0.4;P[I.ar_fenv]=1;P[I.ar_drive]=0.2;P[I.ar_ftype]=sc%3;P[I.ar_evo]=sc%3;
for(let s=0;s<16;s++){P[I.ap_s0+s*5]=s%4;P[I.ap_s0+s*5+1]=s%5;P[I.ap_s0+s*5+2]=(s*3)%7;P[I.ap_s0+s*5+3]=s%2?-1:2;P[I.ap_s0+s*5+4]=1;} P[I.ap_len]=8;P[I.ap_keep]=3;P[I.ap_pj]=sc>12?0.3:0;P[I.ap_pgr]=sc>12?0.3:0;P[I.ap_prat]=sc>12?0.3:0;
const e={P,S:P,bpm:131,beat:0,chord:new Float64Array([57,60,64,67,71,0,0,0,0]),chordN:4,tc:[null,null,null],tnf:[4,4,4],mipFor:f=>Math.max(0,Math.min(NM-1,Math.floor(Math.log2(Math.max(1,f)/20)))),rdT:(tb,o0,o1,ff,p)=>Math.sin(6.283185307179586*p)+0.001*(o0%7)+0.002*(o1%5)*ff};
const a=new X.Arp(sr),N=128,out=[]; for(let b=0;b<1200;b++){ if(b==600){e.chord[4]=74;e.chordN=5;} a.block(e,N); for(let n=0;n<N;n++){a.step(e);out.push(a.oL,a.oR);} e.beat+=N*e.bpm/60/sr; }
fs.writeFileSync('/tmp/arp_'+sc+'.f64',Buffer.from(new Float64Array(out).buffer));
