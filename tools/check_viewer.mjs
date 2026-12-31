// Read-only smoke test. Run after a PlatformIO build with node tools/check_viewer.mjs.
import {readFileSync} from 'node:fs';
import {gunzipSync} from 'node:zlib';
import {join} from 'node:path';
import assert from 'node:assert/strict';
const header=readFileSync(join(process.env.LOCALAPPDATA,'GyverTwink/build/viewer/viewer_data.h'),'utf8');
const source=gunzipSync(Buffer.from(header.split('PROGMEM={')[1].split('}')[0].split(',').map(Number))).toString();
const assets=JSON.parse(source.split('\n')[0].slice('const assets='.length,-1));
const makeRenderer=Function('assets',readFileSync('web/renderer.js','utf8')+';return makeRenderer')(assets);
async function read(path,json=false){
 const r=await fetch('http://'+(process.argv[2]||'192.168.1.148')+'/'+path,{signal:AbortSignal.timeout(6000)});
 assert(r.ok);
 return json?r.json():new Uint8Array(await r.arrayBuffer());
}
const render=makeRenderer(await read('tables'));
const profiles=await read('profiles',true);
const state=await read('sync',true);
const f=await read('frame');
const after=await read('sync',true);
const map=Array.from({length:f.length/5},(_,i)=>Array.from(f.slice(i*5,i*5+5)));
assert.equal(assets.names.length,profiles.length);
for(const [id,p] of profiles.entries()){
 const s=state.slice();s[5]=id;s[14]=p;s[11]=1;
 for(const t of [3000,3777,8543]){
  render(map,s,s[2]+t);
  assert(map.every(q=>q.every(v=>Number.isInteger(v)&&v>=0&&v<=255)),assets.names[id]);
 }
}
console.log(profiles.length,'renderers OK');
if(state[5]===after[5]&&!state[12]&&!state[13]&&state[1]-state[2]>2400){
 // The device response was sampled between these two frame timestamps.
 let best=Infinity;
 for(let t=state[1];t<=Math.min(after[1],state[1]+500);t++){
  render(map,state,t);
  let error=0;
  for(let i=0;i<map.length;i++)for(let j=2;j<5;j++)error+=Math.abs(map[i][j]-f[5*i+j]);
  best=Math.min(best,error/(map.length*3));
 }
 console.log('Active ID',state[5],'best aligned mean channel error',best.toFixed(2));
}
