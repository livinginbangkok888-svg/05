const {F,X}=require('./load.js'); const fs=require('fs'); const I=F.I,sr=48000,NP=F.NP;
const P=new Float64Array(NP); for(let i=0;i<NP;i++)P[i]=F.PD[i][4];
const set=(k,v)=>{if(I[k]===undefined)throw k;P[I[k]]=v};
set('vs_pit',5);set('vs_jit',0.4);set('vx_harm',8);set('vx_unv',0.5);set('vx_car',1);set('vx_det',10);
set('rt_sp_b',5); set('xn_dly',3);set('xn_pdl',3);set('xn_vrb',3);
for(const x of ['_b','_c']){set('dlyon'+x,1);set('rt_dly'+x,3);set('vrbon'+x,1);set('rt_vrb'+x,5);set('pdon'+x,1);set('rt_pdl'+x,6);set('pdpit'+x,7);set('pdsm'+x,0.4);}
set('pdon',1);set('rt_pdl',1);set('pdpit',-5);
const out=require('./fxspec.json'); for(const k in out) set(k,out[k]);
const mapB=new Uint8Array(256*256); for(let i=0;i<mapB.length;i++)mapB[i]=(i*37+((i>>8)*11))&255;
const e={P,S:P,bpm:120,beat:0,chord:new Float64Array([57,60,64,67,0,0,0,0,0]),chordN:4,mapB};
const ps=new X.PShift(); ps.setup(7,0.4,sr); const vs=new X.VStr(sr); vs.block(P,P); const vx=new X.Vox(sr); const sp=new X.SpecSlot(sr,1); const sf=new (globalThis.__SFX)(sr);
const o=[]; for(let b=0;b<800;b++){ vx.block(e,128); sp.block(e,128); sf.prep(e, 6000); for(let n=0;n<128;n++){ const i=b*128+n, x=Math.sin(i*0.031)*Math.sin(i*0.0007)+((i%4000)<20?0.8:0);
  ps.run(x,-x*0.5); vs.step(x,x*0.3); vx.step(x); let r=sp.run(x,x*0.7)?1:0; for(let k=0;k<16;k++) sf.lay[k]=x*(k+1)*0.05; sf.step();
  o.push(ps.oL,ps.oR,vs.oL,vs.oR,vx.oL,vx.oR,sp.wL,sp.wR,sf.oL,sf.oR,sf.vL,sf.vR); } }
fs.writeFileSync('/tmp/fx.f64',Buffer.from(new Float64Array(o).buffer));
