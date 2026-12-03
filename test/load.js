const fs=require('fs'),path=require('path');
globalThis.sampleRate=48000; globalThis.AudioWorkletProcessor=class{constructor(){this.port={postMessage(){},onmessage:null}}}; globalThis.registerProcessor=(n,c)=>{globalThis.__MGC=c};
let src=fs.readFileSync(path.join(__dirname,'../tools/engine_ref.js'),'utf8');
const exp=['GGlitch','Arp','Chops','PShift','VStr','Vox','SpecSlot','DlyU','SendFx','FxRack','EkTrk','VrbU'];
// exporta cada clase justo antes de 'const F=(' termina: inyecta en el return del factory
const k=src.indexOf('const F=('); let mg=src.slice(k);
const ri=mg.lastIndexOf('return {'); mg=mg.slice(0,ri)+'globalThis.__X={'+exp.map(c=>`get ${c}(){return typeof ${c}!=='undefined'?${c}:null}`).join(',')+'};'+mg.slice(ri);
(0,eval)(src.slice(0,k)+mg+';globalThis.__F=F;');globalThis.__SFX=globalThis.__X.SendFx;
module.exports={F:globalThis.__F,X:globalThis.__X};
