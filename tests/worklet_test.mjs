// SPDX-License-Identifier: GPL-3.0-only
import fs from 'node:fs/promises';import assert from 'node:assert/strict';
let Processor;globalThis.AudioWorkletProcessor=class{constructor(){this.messages=[];this.port={postMessage:m=>this.messages.push(m)};}};globalThis.registerProcessor=(_n,c)=>Processor=c;
await import('../web/worklet.js');const module=await WebAssembly.compile(await fs.readFile(new URL('../web/monomi.wasm',import.meta.url)));const p=new Processor({processorOptions:{module}});
p.command(['key',60,100]);let peak=0;for(let i=0;i<1000;i++){const l=new Float32Array(128),r=new Float32Array(128);p.process([],[[l,r]]);for(const v of l){assert(Number.isFinite(v));peak=Math.max(peak,Math.abs(v));}}assert(peak>0&&peak<=.751);
const saved=p.project();p.command(['load',saved]);assert.deepEqual(p.project(),saved);const bad=structuredClone(saved);bad.params[0]=NaN;p.command(['load',bad]);assert.deepEqual(p.project(),saved);assert(p.messages.some(m=>m.type==='error'));
for(let i=0;i<79;i++){const invalid=structuredClone(saved);invalid.params[i]=Infinity;assert.throws(()=>p.validate(invalid));}
assert(p.messages.filter(m=>m.type==='state').every(m=>m.state.display.length<=64*56));console.log('MonoMI WASM sound, project roundtrip, invalid-import preservation and display bounds passed; peak',peak);


const {checkPatchStorage}=await import('./patch_worklet_check.mjs');
checkPatchStorage(p,p.messages);
