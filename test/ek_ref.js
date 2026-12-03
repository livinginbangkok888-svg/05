const {X}=require('./load.js'); const fs=require('fs'); const sr=48000,o=[];
for(let sc=0;sc<12;sc++){ const t=new X.EkTrk(sr); const v=new Float64Array(24); v[0]=sc==11?0:1;v[1]=0.3;v[2]=7;v[3]=900;v[4]=sc%2?6:0;v[5]=1;v[6]=sc%7;v[7]=600;v[8]=0.4;v[9]=0.6;v[10]=sc%3==0?1:0;v[11]=sc%4==1?0.5:0;v[12]=sc%5==2?0.5:0;v[13]=sc%3;v[14]=0.3+0.05*sc;v[15]=0.2;v[16]=0.3;v[17]=sc%2;v[18]=sc%4;v[19]=0.7;v[20]=0.6;v[21]=0.5;v[22]=0.6;v[23]=sc==7?8000:0;
 const L=new Float64Array(128),R=new Float64Array(128),sE=[new Float64Array(128),new Float64Array(128)],sR=[new Float64Array(128),new Float64Array(128)];
 for(let b=0;b<300;b++){ if(b==150&&sc==10)v[0]=0; for(let n=0;n<128;n++){const i=b*128+n;L[n]=Math.sin(i*0.013)*0.7+((i%5000)<10?0.9:0);R[n]=Math.sin(i*0.019)*0.5;} sE[0].fill(0);sE[1].fill(0);sR[0].fill(0);sR[1].fill(0); t.run(L,R,128,v,sE,sR,110); for(let n=0;n<128;n++)o.push(L[n],R[n],sE[0][n],sR[1][n]); } }
fs.writeFileSync('/tmp/ek.f64',Buffer.from(new Float64Array(o).buffer));
