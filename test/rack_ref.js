const {F,X}=require('./load.js'); const fs=require('fs'); const I=F.I,sr=48000,NP=F.NP;
const P=new Float64Array(NP); for(let i=0;i<NP;i++)P[i]=F.PD[i][4];
const set=(k,v)=>{if(I[k]===undefined)throw k;P[I[k]]=v};
set('rect',0.3);set('xor',5);set('dith',0.01);set('crush',8);set('reso',0.4);set('soft',0.3);set('mosh',0.5);set('dech',3000);set('afint',1);set('drv',1.5);set('dspag',1);set('phmix',0.7);set('flmix',0.6);set('phdep',0.5);set('fldep',0.6);set('phfb',0.5);set('flfb',0.5);set('fldl',3);set('exdl',8);set('exw',1.2);set('exmix',0.7);set('vowq',2);set('dmo_on',1);set('dmo_type',0);set('dmo_depth',0.6);set('dmo_fb',0.4);set('dmo_mix',0.5);set('exlo',300);
const SIN=new Float64Array(16384); for(let i=0;i<16384;i++)SIN[i]=Math.sin(i/16384*6.283185307179586);
const qE=new Float64Array(32); qE[0]=0.6;qE[1]=0.5;qE[2]=0.5;qE[3]=0.5;qE[4]=1;qE[8]=1;qE[9]=1;qE[24]=0.5;
const vwC=new Float64Array(18); for(let i=0;i<18;i++)vwC[i]=[0.806,0.242,0.0726][i%3];
const f={S:P,eq:[100,1000,8000,3,-2,4],tLP:9000,tHP:80,dspT:1,fold:1.5,phOn:true,flOn:true,phsy:8,flsy:3,gsy:4,phR:0.4,flR:0.3,cWidth:1.4,drv:2,dnrm:0.9,dAm:0.5,chM:0.6,chD:100,cinc:0.31/sr,vwM:0.4,wLo:0.8,wMid:1.3,wHi:1.5,wPh:0.2,wAL:0.02,wAH:0.2,blurM:0.5,blFb:0.7,blIn:0.71,blDamp:0.5,lcA:0.01,hiss:0.01,srr:0.4,qz:64,lfmix:0.5,gInc:0.0001,gwid:0.6,gK:0.05,qE,ottLo:200,ottHi:3000,vwC};
const e={P,S:P,beat:0,bpm:120,drx:0,sc25:0.01,sc:0.002,dcC:0.995,agK:0.001,SIN};
const R=new X.FxRack(sr,1234); const o=[]; const MM=+(process.argv[2]||0x7ffff)&~(1<<15)&~(1<<17)&~(1<<18); const m=()=>MM;
for(let b=0;b<600;b++){ R.block(e,f); for(let n=0;n<128;n++){const i=b*128+n; R.iL=Math.sin(i*0.021)*0.6+((i%3000)<30?0.9:0); R.iR=Math.sin(i*0.017)*0.5; R.run(e,m(),f); o.push(R.oL,R.oR);} e.beat+=128*2/sr; }
fs.writeFileSync('/tmp/rack.f64',Buffer.from(new Float64Array(o).buffer));
