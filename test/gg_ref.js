const fs=require('fs'),path=require('path');
globalThis.sampleRate=48000; globalThis.AudioWorkletProcessor=class{constructor(){this.port={postMessage(){},onmessage:null}}}; globalThis.registerProcessor=()=>{};
let src=fs.readFileSync(path.join(__dirname,'../tools/engine_ref.js'),'utf8');
src=src.replace('/* ---------- ARPEGGIATOR','globalThis.__GG=GGlitch;globalThis.__GDKN=GDKN;globalThis.__GDH=GDH;globalThis.__GDST=GDST;globalThis.__GDSF=GDSF;globalThis.__GDPL=GDPL;\n/* ---------- ARPEGGIATOR');
(0,eval)(src+';globalThis.__F=F;');
const F=__F,I=F.I,GG=__GG; const sc=process.argv[2]|0;
function run(sc){ const sr=48000,NP=F.NP; const P=new Float64Array(NP); for(let i=0;i<NP;i++)P[i]=F.PD[i][4]; const S=P;
 const e={P,S,bpm:123,beat:0,chord:new Float64Array([57,60,64,67,71]),chordN:5,drKeyOff:0,drKeyOn:0,rcF:new Float64Array(8),dsHit(){}};
 const g=new GG(sr); let dm=sc>=2;
 if(!dm){ P[I.gg_on]=1;P[I.gg_gl]=1;P[I.gg_gr]=1;P[I.gg_cx]=sc?0.8:0.5;P[I.gg_trig]=sc?1:0;P[I.gg_rate]=12;P[I.gg_pal]=sc?1:0;P[I.gg_ratch]=3;P[I.gg_ratp]=0.5;P[I.gg_motion]=0.6; }
 else { const kit=new Float64Array(__GDKN*8); for(let t=0;t<8;t++)for(let k=0;k<__GDKN;k++)kit[t*__GDKN+k]=g.dk[t*__GDKN+k];
   for(let t=0;t<8;t++){ kit[t*__GDKN]=((sc-2)*8+t)%46; kit[t*__GDKN+6]=0.2+0.1*t; kit[t*__GDKN+3]=1+(t%3); kit[t*__GDKN+2]=120+t*40; if(sc==7){kit[t*__GDKN+8]=0.3;kit[t*__GDKN+28]=0.5;kit[t*__GDKN+23]=3;kit[t*__GDKN+24]=0.5;kit[t*__GDKN+25]=20;kit[t*__GDKN+30]=1;} }
   g.setDKit(kit); const A=new Float32Array(__GDPL); A[0]=16; for(let t=0;t<8;t++)for(let s=0;s<16;s++){ if(((s*3+t*5)%7)<3){const o=__GDH+(t*__GDST+s)*__GDSF; A[o]=0.5+0.05*s; A[o+1]=100; if(s==6){A[o+6]=3;} if(s==11&&sc==7){A[o+11]=8;A[o+7]=2;A[o+5]=1;} if(s==13)A[o+19]=0.2;}} g.setDPat(0,A);
   P[I.gd_play]=0; if(sc==7){P[I.dl_add]=0.4;P[I.dl_chaos]=0.5;P[I.dl_pp]=0.5;P[I.dl_rcut]=0.5;P[I.gd_vary]=0.6;}
   if(sc==6){g.isDr=0;} else g.isDr=1; }
 const N=128,out=[]; for(let b=0;b<1500;b++){ if(dm){ g.dmode=1; g.dblock(e,N);} else g.block(e,N); g.scan(); for(let n=0;n<N;n++){ g.step(Math.sin(n*0.05)*0.1,0); out.push(g.xL+g.gL, g.xR+g.gR); } e.beat+=N*e.bpm/60/sr; }
 return out; }
const o=run(sc); fs.writeFileSync('/tmp/gg_js_'+sc+'.f64',Buffer.from(new Float64Array(o).buffer));
let s=0;for(const x of o)s+=Math.abs(x); console.log('js',sc,s);
