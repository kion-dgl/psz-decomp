// Maintainer tool. The inputs are authored geometry and material names.
// Do not read a ROM, a model export, or a game asset directory here.
import {createRequire} from 'node:module';
import {resolve} from 'node:path';
import {writeFileSync} from 'node:fs';
import {deflateSync} from 'node:zlib';
import {buildLibrary} from './library.mjs';
import {moonGeometry} from './moon.mjs';
import {official} from './official.mjs';
import {tentacle} from './arena.mjs';
import {fields} from './fields.mjs';

const require=createRequire(resolve(process.argv[2]||'.','package.json'));
const T=require('three'), sharp=require('sharp');
const words=(...a)=>Buffer.from(new Uint32Array(a).buffer);
const floats=a=>Buffer.from(new Float32Array(a).buffer);
function label(s) {
  if (s.length>16) throw Error('Long label '+s);
  const b=Buffer.alloc(16); b.write(s); return b;
}
const rooms=[
  {room:'s00e_sa1',x:-7.87671,z:57.96216,yaw:Math.atan2(1.28003,4.81958)},
  {room:'s00e_sa2',x:-3.7,y:0,z:-5.12,yaw:.64},
  {room:'s00e_sa2',y:0,z:13,yaw:Math.atan2(1.28198,4.80859)},
  ...fields
];
const base=[Buffer.from('PSZB'),words(1,fields.length)];
for (const {bg,sideMask,path,room,x,y,z,yaw} of rooms)
  base.push(words(bg,sideMask),label(room||path?.split('/')[1]||''),floats([x??0,y??0,z??0,yaw??0]));

const meshes=[];
async function record(id,{xyz,uv,rgb,color=rgb,idx,indices=idx,tex},idle=1,action=0,name='') {
  let w=1,h=1,pixels=words(0xffffffff);
  if (tex) {
    const {data,info}=await sharp(tex).resize(512,512,{fit:'inside',withoutEnlargement:true})
      .toColourspace('srgb').ensureAlpha().raw().toBuffer({resolveWithObject:true});
    w=info.width; h=info.height; pixels=data;
  }
  if (xyz.length!==3*color.length*(idle+action) || uv.length!==color.length*2)
    throw Error('Bad shape '+id);
  meshes.push(Buffer.concat([label(name),words(id,color.length,indices.length,idle,action,w,h,0,0,0),
    pixels,Buffer.from(new Uint32Array(indices).buffer),floats(uv),Buffer.from(new Uint32Array(color).buffer),floats(xyz)]));
}
for (const m of await buildLibrary(T,sharp)) await record(0,m);
for (const id of [1,18]) await record(id,official(T,id===1),16,16);
for (const [i,f] of fields.entries()) {
  if (f.path) continue;
  for (const [tex,m] of moonGeometry(T,f.bg===51)) await record(81+i,m,1,0,tex.split('/').at(-1));
}
await record(82+fields.length,tentacle(T),32,0,'tentacle_04');
const data=Buffer.concat([...base,words(meshes.length),...meshes]);
const packed=deflateSync(data,{level:9});
writeFileSync(new URL('story.pszb',import.meta.url),packed);
console.log(`Authored story base: ${meshes.length} meshes, ${data.length} bytes, ${packed.length} compressed`);
