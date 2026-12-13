// SPDX-License-Identifier: GPL-3.0-only
import assert from 'node:assert/strict';
import fs from 'node:fs';
const e=new WebAssembly.Instance(new WebAssembly.Module(fs.readFileSync(new URL('../web/monomi.wasm',import.meta.url)))).exports;
const tempos=[[128,132,126,136,130,124,134,128,138,132,126,140,130,136,124,134],[64,68,72,60,76,66,70,62,80,74,68,72,64,78,66,70],[132,136,138,128,140,134,142,130,136,138,132,144,128,140,134,138]];
const patterns=new Set(),sounds=new Set();
for(let i=16;i<64;i++){
 e.af_init();e.vf_preset_load(i);const bank=Math.floor(i/16)-1;
 assert.equal(e.af_control_get(4),0);assert.equal(e.vf_setting(0),tempos[bank][i%16]);
 const seq=Array.from({length:128},(_,k)=>e.vf_step(k));
 patterns.add(JSON.stringify(seq));sounds.add(JSON.stringify(Array.from({length:79},(_,k)=>e.vf_get(k))));
 const root=[4,2,9][bank],scale=bank===1?[0,2,3,5,7,9,10]:[0,2,3,5,7,8,10];
 for(const n of seq)if(n)assert.ok(scale.includes((n-1-root+120)%12),`patch ${i}: note ${n-1}`);
 for(let page=0;page<8;page++)assert.ok(seq.slice(page*16,page*16+16).some(Boolean));
 e.af_button(1,1,0);e.af_button(1,0,0);assert.equal(e.af_control_get(4),1);
 let energy=0,peak=0;
 const blocks=Math.ceil(128*15/e.vf_setting(0)*44100/256);
 for(let b=0;b<blocks;b++){e.af_render(256);const audio=new Float32Array(e.memory.buffer,e.af_output(),512);for(const v of audio){assert.ok(Number.isFinite(v)&&Math.abs(v)<=.751);energy+=v*v;peak=Math.max(peak,Math.abs(v));}}
 assert.ok(energy>.01,`silent sequence ${i}`);assert.ok(peak>.002,`quiet sequence ${i}: ${peak}`);
}
assert.equal(patterns.size,48);assert.equal(sounds.size,48);
console.log('MonoMI: 48 unique sounds/full eight-bar sequences, all pages, keys, BPM, bounded sequence-only audio passed.');
