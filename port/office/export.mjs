// Standalone, self-contained GLBs of the office, without any character assets.
// Vertex colors hold the baked lighting and are converted to linear glTF RGB.
import { mkdirSync, writeFileSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { pathToFileURL } from 'node:url';
import { createRequire } from 'node:module';
import { buildLibrary } from './library.mjs';

const [, , source, target] = process.argv;
if (!target) throw Error('Usage: node export.mjs PATH_TO_PSZ_GODOT OUTPUT_DIRECTORY');
const require=createRequire(resolve(source,'package.json'));
const three=await import(pathToFileURL(join(require.resolve('three'),'../three.module.js')));
const sharp=require('sharp');
mkdirSync(target,{recursive:true});

function glb(parts) {
  const primitives=[], buffers=[], bufferViews=[], accessors=[], materials=[], images=[], textures=[];
  const doc={asset:{version:'2.0'}, scene:0, scenes:[{nodes:[0]}], nodes:[{name:'Principal’s office',mesh:0}],
    meshes:[{primitives}], buffers,bufferViews,accessors,materials,images,textures,
    samplers:[{magFilter:9728,minFilter:9986,wrapS:33071,wrapT:33071}],
    extensionsUsed:['KHR_materials_unlit']};
  const binary=[];
  let length=0;
  function view(bytes) {
    const pad=(4-bytes.length%4)%4;
    binary.push(bytes,Buffer.alloc(pad));
    bufferViews.push({buffer:0,byteOffset:length,byteLength:bytes.length});
    length+=bytes.length+pad;
    return bufferViews.length-1;
  }
  function attr(data,type,channels,extras={}) {
    const bufferView=view(Buffer.from(data.buffer));
    accessors.push({bufferView,componentType:data instanceof Float32Array?5126:5125,count:data.length/channels,type,...extras});
    return accessors.length-1;
  }
  for (const part of parts) {
    const min=[Infinity,Infinity,Infinity],max=[-Infinity,-Infinity,-Infinity];
    const xyz=new Float32Array(part.xyz);
    xyz.forEach((x,i)=>{ min[i%3]=Math.min(min[i%3],x); max[i%3]=Math.max(max[i%3],x); });
    const attributes={POSITION:attr(xyz,'VEC3',3,{min,max})};
    const indices=attr(new Uint32Array(part.indices),'SCALAR',1);
    const pbr={metallicFactor:0,roughnessFactor:1};
    const mat={doubleSided:true,extensions:{KHR_materials_unlit:{}},pbrMetallicRoughness:pbr};
    if(part.tex) {
      attributes.TEXCOORD_0=attr(new Float32Array(part.uv),'VEC2',2);
      images.push({bufferView:view(part.tex),mimeType:'image/png'});
      textures.push({source:images.length-1,sampler:0});
      pbr.baseColorTexture={index:textures.length-1};
      mat.alphaMode='MASK';
    } else {
      const colors=new Float32Array(part.color.length*3), c=new three.Color();
      part.color.forEach((v,i)=>c.setHex(v).toArray(colors,i*3));
      attributes.COLOR_0=attr(colors,'VEC3',3);
    }
    primitives.push({attributes,indices,material:materials.length});
    materials.push(mat);
  }
  buffers.push({byteLength:length});
  const json=Buffer.from(JSON.stringify(doc));
  const pad=Buffer.alloc((4-json.length%4)%4,32);
  const size=json.length+pad.length;
  const words=(...v)=>Buffer.from(new Uint32Array(v).buffer);
  return Buffer.concat([words(0x46546c67,2,28+size+length,size,0x4e4f534a),json,pad,words(length,0x004e4942),...binary]);
}
for (const detail of [true,false]) {
  const parts=await buildLibrary(three,sharp,detail);
  const path=join(target,detail?'office-high.glb':'office-game.glb');
  writeFileSync(path,glb(parts));
  console.log(path,parts.reduce((n,p)=>n+p.indices.length/3,0),'triangles');
}
