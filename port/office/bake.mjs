// Build a local desktop pack from a user's psz-godot checkout. Nothing is
// embedded in the executable. The rig is sampled here so the SDL host needn't
// link a glTF loader or run a second animation engine.
import { readFileSync, writeFileSync, appendFileSync } from 'node:fs';
import { resolve, join, dirname } from 'node:path';
import { createRequire } from 'node:module';
import { pathToFileURL } from 'node:url';
import { arenaMotions } from './arena.mjs';
import { fields } from './fields.mjs';
import { lettering } from './lettering.mjs';
import { buildLibrary } from './library.mjs';
import { bakeStoryStages, camera } from './city.mjs';
import { addMarketActors } from './market.mjs';

const [, , source, output, principal, market] = process.argv;
if (!principal) throw Error('Usage: node bake.mjs PATH_TO_PSZ_GODOT OUTPUT.bin rigged-principal.glb [market.bin]');
const require = createRequire(resolve(source, 'package.json'));
const sharp = require('sharp');
const three = await import(pathToFileURL(join(require.resolve('three'), '../three.module.js')));
const { GLTFLoader } = await import(pathToFileURL(require.resolve('three/addons/loaders/GLTFLoader.js')));
const assets = resolve(source, 'assets');
globalThis.self = globalThis;
globalThis.createImageBitmap = async blob => ({ bytes: Buffer.from(await blob.arrayBuffer()) });
async function glb(path) {
  const buf = readFileSync(path);
  const manager=new three.LoadingManager();
  manager.setURLModifier(url=>url.endsWith('.png') && !url.includes('/') ?
    'data:image/png;base64,'+readFileSync(join(dirname(path),url)).toString('base64') : url);
  return new GLTFLoader(manager).parseAsync(buf.buffer.slice(buf.byteOffset, buf.byteOffset + buf.length), '');
}
const words = (...n) => Buffer.from(new Uint32Array(n).buffer);
const chunks = [];
// The sampled HUmar and the idle GLB share their UV layout. Carry the
// head joint weights across by texel, including the entire ponytail.
const humarWeights=new Map();
const texel=(uv,i)=>Math.round(128*uv[i*2])+128*Math.round(128*uv[i*2+1]);
async function add(id, xyz, uv, color, indices, idle, action, texture, neck, grip=[]) {
  let pixels = Buffer.from([255,255,255,255]), w = 1, h = 1;
  if (texture) {
    const img = await sharp(texture).resize(512, 512, { fit: 'inside', withoutEnlargement: true })
      .toColourspace('srgb').ensureAlpha().raw().toBuffer({ resolveWithObject: true });
    pixels = img.data;
    w = img.info.width;
    h = img.info.height;
  }
  const n = color.length;
  if (id===73) {
    neck=[-.04,1.48,.03]; // sampled HUmar's neck in spawn coordinates
    color=color.map((c,i)=>{
      const weight=humarWeights.get(texel(uv,i));
      if (weight===undefined) throw Error('Unmapped HUmar vertex');
      return c | weight<<24;
    });
  }
  if (!n || uv.length !== n * 2 || xyz.length !== n * 3 * (idle + action) ||
      !xyz.every(Number.isFinite) || !uv.every(Number.isFinite)) throw Error('Invalid mesh ' + id);
  chunks.push(Buffer.concat([words(id,n,indices.length,idle,action,w,h),
    Buffer.from(new Float32Array(neck ?? [0,0,0]).buffer), pixels,
    Buffer.from(new Uint32Array(indices).buffer), Buffer.from(new Float32Array(uv).buffer),
    Buffer.from(new Uint32Array(color).buffer), Buffer.from(new Float32Array(xyz).buffer),
    Buffer.from(new Float32Array(grip).buffer)]));
}

// Slot 0 is the set. Slot 1 is the Principal. Slots 2..15 follow the game's
// class IDs. Two regular briefing guests use the same skeleton as the player.
const room=await buildLibrary(three,sharp);
console.log('Game room:', room.reduce((n,m)=>n+m.indices.length/3,0), 'triangles');
for (const mesh of room)
  await add(0, mesh.xyz, mesh.uv, mesh.color, mesh.indices, 1, 0, mesh.tex);

const anim = {}, hunterClips = {};
let sarisa, kai;
const stands=(await glb(join(assets,'player/animations/npc_idles.glb'))).animations;
for (const sex of ['m','w']) {
  const clips = (await glb(join(assets,'player/animations',sex==='m'?'saber_m.glb':'saver_w.glb'))).animations;
  anim[sex] = [stands.find(c=>c.name===(sex==='m'?'pso_ro_stand':'pso_f_ro_stand')),
               clips.find(c=>c.name.endsWith('_walk'))];
  const motion=suffix=>clips.find(c=>c.name.endsWith(suffix));
  const slicer=await glb(join(assets,'player/animations','slicer_'+sex+'.glb'));
  const unarmed=await glb(join(assets,'player/animations','common_'+sex+'.glb'));
  const ready=unarmed.animations.find(c=>c.name.endsWith('_wait'));
  // Matching slots on all 56 hunters keep the saved head and palette
  // intact during a sprint, an unarmed hit, a lift or a shouted reply.
  hunterClips[sex]=[motion('_dam_d'),motion('_dam_d_wa'),slicer.animations.find(c=>c.name.endsWith('_atk1')),ready,
                    motion('_run'),unarmed.animations.find(c=>c.name.endsWith('_atk1')),
                    anim[sex][0].clone(),anim[sex][0].clone()];
  if (sex==='m') kai=[motion('_dam_d'),motion('_dam_d_wa'),motion('_run'),ready,anim.m[0].clone(),anim.m[0].clone(),anim.m[0].clone()];
  if (sex==='w') sarisa=[motion('_run'),stands.find(c=>c.name==='pso_f_emote_bow'),motion('_tec'),motion('_dam_n'),
                         ...Array.from({length:5},()=>anim.w[0].clone())];
}

const wave=anim.w[0].clone(), ride=anim.w[0].clone();

// Lead into the empty-handed slicer swing with a squat. Rotate in stage
// space since left and right limbs have different local bone axes.
function storyPose(scene, pose, t) {
  const original=[];
  function bend(name, angle, direction=[1,0,0]) {
    const bone=scene.getObjectByName(name);
    original.push([bone,bone.quaternion.clone()]);
    const axis=new three.Vector3(...direction).applyQuaternion(bone.parent.getWorldQuaternion(new three.Quaternion()).invert());
    bone.quaternion.premultiply(new three.Quaternion().setFromAxisAngle(axis, angle*t));
  }
  const roll=[0,0,1];
  if (pose==='scoop') {
    bend('010_Hip',1.48);
    bend('090_Head',-.84);
    bend('060_RArm01',-2.02);
    bend('070_RArm02',.32);
    bend('030_LArm01',-2.32);
    bend('120_RLeg01',-2.90);
    bend('100_LLeg01',-2.90);
    bend('130_RLeg02',2.05);
    bend('110_LLeg02',2.05);
  } else if (pose==='call') {
    bend('020_Spine',.25);
    bend('090_Head',-.47);
    bend('030_LArm01',-1.19);
    bend('060_RArm01',-1.19);
    bend('040_LArm02',-1.91);
    bend('070_RArm02',-1.91);
  } else if (pose==='support') {
    bend('020_Spine',.58);
    bend('090_Head',.32);
    bend('030_LArm01',1.29,roll);
    bend('060_RArm01',-1.29,roll);
    bend('040_LArm02',.25);
    bend('070_RArm02',.25);
    bend('100_LLeg01',-.33);
    bend('110_LLeg02',.66);
    bend('120_RLeg01',-.44);
    bend('130_RLeg02',.95);
  } else if (pose==='ride') {
    for (const [thigh,knee] of [['120_RLeg01','130_RLeg02'],['100_LLeg01','110_LLeg02']]) {
      bend(thigh,-1.38);
      bend(knee,1.54);
    }
    bend('100_LLeg01',.38,roll);
    bend('120_RLeg01',-.38,roll);
    bend('020_Spine',.25);
    bend('030_LArm01',-1.4);
    bend('060_RArm01',-1.4);
  } else if (pose==='wave') {
    bend('030_LArm01',2.38,roll);
    bend('060_RArm01',-2.38,roll);
    bend('040_LArm02',-.49);
    bend('070_RArm02',-.49);
  } else if (pose==='flowers') {
    bend('060_RArm01',-.44);
    bend('070_RArm02',-.93);
    bend('090_Head',.22);
  } else if (pose==='signal') {
    bend('020_Spine',.14);
    bend('060_RArm01',-1.66);
    bend('070_RArm02',-.13);
    bend('030_LArm01',.31);
  } else if (pose==='carry') {
    bend('030_LArm01',-1.17);
    bend('060_RArm01',-1.17);
    bend('040_LArm02',-.46);
    bend('070_RArm02',-.46);
  } else if (pose==='lift') {
    bend('010_Hip',1.05);
    bend('090_Head',-.5);
    for (const [thigh,knee] of [['120_RLeg01','130_RLeg02'],['100_LLeg01','110_LLeg02']]) {
      bend(thigh,-2.32);
      bend(knee,1.98);
    }
    bend('060_RArm01',-.89);
    bend('030_LArm01',-.94);
  } else if (pose==='balance') {
    // One boot slips, arms flail in opposite directions.
    const wave=Math.sin(t*4*Math.PI);
    bend('020_Spine',-.45);
    bend('090_Head',.58);
    bend('120_RLeg01',-1.04);
    bend('130_RLeg02',.38);
    bend('060_RArm01',-1.25+.48*wave,roll);
    bend('030_LArm01',1.38+.48*wave,roll);
    bend('040_LArm02',-.6);
  } else if (pose==='kick') {
    bend('020_Spine',-.56);
    bend('090_Head',.63);
    bend('120_RLeg01',-1.84);
    bend('130_RLeg02',.22);
    bend('100_LLeg01',-.47);
    bend('110_LLeg02',1.55);
    bend('060_RArm01',.9);
    bend('030_LArm01',-.87);
    bend('040_LArm02',-.6);
  } else if (pose==='mourn') {
    // Reach first, pause, draw the hands back and lower the head last.
    const progress=t;
    t=Math.min(1,progress*2.5);
    const withdraw=Math.max(0,Math.min(1,(progress-.57)/.25));
    bend('020_Spine',.66+.18*withdraw);
    bend('090_Head',.03+.56*Math.max(0,(progress-.80)*5));
    bend('120_RLeg01',-1.55);
    bend('130_RLeg02',1.60);
    bend('110_LLeg02',1.52);
    bend('060_RArm01',-1.54+1.19*withdraw);
    bend('030_LArm01',-1.45+1.25*withdraw);
  } else if (pose==='kneel') {
    bend('020_Spine',.55);
    bend('090_Head',.16);
    bend('120_RLeg01',-1.52);
    bend('130_RLeg02',1.53);
    bend('110_LLeg02',1.52);
    bend('060_RArm01',-.94);
    bend('030_LArm01',-1.27);
  } else if (pose==='reach') {
    bend('090_Head',-.28);
    bend('060_RArm01',-1.93);
    bend('070_RArm02',-.28);
  }
  // A mixer skips unchanged tracks when sampling the same time twice.
  return ()=>{ for (const [bone,q] of original) bone.quaternion.copy(q); };
}

async function actor(id, path, height, sex, png, shopIdle) {
  const { scene, animations } = await glb(path);
  const meshes = [];
  scene.traverse(o => { if (o.isMesh) meshes.push(o); });
  const seated=id===1;
  const player=(id>=2 && id<=15) || (id>=30 && id<72);
  const neck=player ? new three.Vector3() : null;
  let [idle, action] = sex ? anim[sex] : (seated?['seated_idle','seated_speak']:['idle','speak'])
    .map(name=>animations.find(a=>a.name===name));
  if (shopIdle) {
    // The clerks behind counters have only upper-body bones.
    idle=stands.find(c=>c.name===shopIdle).clone();
    idle.tracks=idle.tracks.filter(t=>scene.getObjectByName(t.name.split('.')[0]));
    action=null;
  }
  if (!idle || (!action && !shopIdle)) throw Error('Missing animation clips on ' + path);
  const mixer = new three.AnimationMixer(scene);
  const frames = meshes.map(() => []);
  const bounds = new three.Box3(), v = new three.Vector3();
  // One-shot clips include their last pose so a fallen hunter can stay down.
  const extra=player?[...hunterClips[sex]]:id===17?sarisa:id===16?kai:[];
  if (id===5) extra.push(wave);
  if (id===11) extra.push(ride);
  const flowers=id===22?idle.clone():null;
  const signal=id===22 || id===8?idle.clone():null;
  if (flowers) extra.push(flowers);
  if (signal) extra.push(signal);
  if (id===23) extra.push(hunterClips.m[4]);
  const grip=[];
  if (extra.some(c=>!c)) throw Error('Missing story motion on ' + path);
  const idleFrames=16, actionFrames=action?16*(1+extra.length):0;
  for (const clip of [idle,action,...extra].filter(Boolean)) {
    mixer.stopAllAction();
    const motion=mixer.clipAction(clip).play();
    const once=extra.includes(clip) && id!==23 && clip!==sarisa[0] && clip!==kai[2] && !(player && clip===extra[4]);
    const pose=clip===flowers?'flowers':clip===signal?'signal':clip===wave?'wave':clip===ride?'ride':
      player && clip===extra[6]?'lift':player && clip===extra[7]?'call':
      clip===kai[6]?'support':clip===kai[5]?'carry':clip===kai[4]?'lift':
      ['balance','kick','kneel','reach','mourn'][sarisa.indexOf(clip)-4];
    if (once) {
      motion.setLoop(three.LoopOnce,1);
      motion.clampWhenFinished=true;
    }
    const lean=clip===sarisa[1];
    const toss=player && clip===extra[2];
    const hand=toss || clip===flowers?'070_RArm02':id===17 && clip===sarisa[2]?'040_LArm02':null;
    const hip=scene.getObjectByName('010_Hip');
    for (let f=0;f<16;f++) {
      const u=f/(once?15:16);
      // Frames 3 and 11 are snow pickup and release, respectively.
      const time=toss?[0,0,0,0,0,0,0,.10,.17,.22,.26,.30,.37,.58,.74,1][f]:u*(lean ? .46 : 1);
      mixer.setTime(clip.duration*time);
      const restore=toss && f<6?storyPose(scene,'scoop',Math.sin(Math.PI*f/6)):pose?storyPose(scene,pose,u):null;
      scene.updateMatrixWorld(true);
      if (player && clip===idle && !f) scene.getObjectByName('090_Head').getWorldPosition(neck);
      // Damage ends half a step behind its origin. The recovery starts
      // with the pelvis at zero. Match the two roots at ground contact.
      const shift=(player || id===16) && clip===extra[0] ? hip.getWorldPosition(new three.Vector3()).multiplyScalar(-u) : null;
      let floor=Infinity;
      meshes.forEach((mesh, i) => {
        mesh.skeleton?.update();
        for (let j=0; j<mesh.geometry.attributes.position.count; j++) {
          mesh.getVertexPosition(j, v).applyMatrix4(mesh.matrixWorld);
          if (clip === idle && !f) bounds.expandByPoint(v);
          if (shift) { v.x+=shift.x; v.z+=shift.z; }
          floor=Math.min(floor,v.y);
          frames[i].push(v.x,v.y,v.z);
        }
      });
      const lift=once && (toss || pose || floor<bounds.min.y)?bounds.min.y-floor:0;
      if (lift) meshes.forEach((mesh,i)=>{
        const xyz=frames[i];
        for (let j=xyz.length-3*mesh.geometry.attributes.position.count+1;j<xyz.length;j+=3)
          xyz[j]+=lift;
      });
      if (hand) {
        const point=scene.getObjectByName(hand).localToWorld(new three.Vector3(.34,0,0));
        grip.push(point.x,point.y+lift-bounds.min.y,point.z);
      }
      restore?.();
    }
  }
  const scale = idle?.name === "seated_idle" ? 1 : height / (bounds.max.y - bounds.min.y);
  if (player) {
    neck.y-=bounds.min.y;
    neck.multiplyScalar(scale);
  }
  for (const [i, mesh] of meshes.entries()) {
    const xyz = frames[i], geo = mesh.geometry, mat = mesh.material;
    for (let j=0; j<xyz.length; j+=3) {
      xyz[j] *= scale;
      xyz[j+1] = (xyz[j+1] - (idle?.name === "seated_idle" ? 0 : bounds.min.y)) * scale;
      xyz[j+2] *= scale;
    }
    const tex = png ?? mat.map?.image?.bytes;
    if (!tex) throw Error('Missing base color in ' + path);
    const n = geo.attributes.position.count;
    const uv = [];
    for (let j=0; j<n; j++) uv.push(geo.attributes.uv.getX(j), geo.attributes.uv.getY(j));
    const color=Array(n).fill(0xffffff);
    // The CAST proxy also needs its head weights for the Ogi pickup.
    if (player || id===22) {
      const {skinIndex,skinWeight}=geo.attributes;
      for (let j=0;j<n;j++) {
        let weight=0;
        for (let k=0;k<4;k++)
          if (mesh.skeleton.bones[skinIndex.getComponent(j,k)].name==='090_Head')
            weight+=Math.round(255*skinWeight.getComponent(j,k));
        color[j]|=weight<<24;
        if (id===2) humarWeights.set(texel(uv,j),weight);
      }
    }
    await add(id, xyz, uv, color,
      geo.index?.array ?? Array.from({length:n}, (_,j)=>j), idleFrames, actionFrames, tex, neck?.toArray(),
      grip.map(x=>x*scale));
  }
}
await actor(1, principal, 1.85);
await actor(18, principal, 1.85);
const playerPaths=[];
for (let id=0; id<14; id++) for (let head=0;head<4;head++) {
  const name = 'pc_' + String(id).padStart(2,'0') + head;
  const dir = join(assets,'player',name);
  const stem=join(dir,'textures',name+'_');
  playerPaths.push(stem);
  await actor(head?30+id*3+head-1:id+2, join(dir, name + '_000.glb'), id%2 ? 1.63 : 1.75,
              id%2 ? 'w':'m', stem+'000.png');
}
for (const [id, stem, sex] of [[16,'kai/pc_a01_000','m'],[17,'sarisa/pc_a00_000','w']]) {
  const path = join(assets,'npcs',stem);
  await actor(id,path + '.glb',id===16 ? 1.81:1.58,sex,path + '.png');
}
await bakeStoryStages(three, glb, add, join(assets,'stages'), sharp);
if (market) await addMarketActors(readFileSync(market),sharp,add,camera);
for (const [id, name, sex, height] of [
  [21,'np_001_00_0','w',1.68], [22,'dorn','m',1.95], [23,'dr_carlo','m',1.77],
  [24,'elio','w',1.6], [25,'mira','w',1.62], [26,'ren','m',1.7],
  [27,'np_009_00_0','m',2.10], [28,'np_003_00_0','w',1.61], [29,'np_000_00_0','w',1.6]
]) {
  const path=join(assets,'npcs',name,name);
  const clerk={21:'pso_f_sa_stand',27:'pso_ro_stand',28:'pso_f_sh_stand',29:'pso_f_sa_stand'};
  await actor(id,path+'.glb',height,sex,path+'.png',clerk[id]);
}
await arenaMotions(three,glb,add,assets,81+fields.length);
const pack = Buffer.concat([Buffer.from('PSZO'), words(13,chunks.length),
  words(fields.length,...fields.flatMap(f=>[f.bg,f.sideMask])),
  Buffer.from(new Float32Array([camera.y,camera.z,camera.tilt,camera.zoom]).buffer),
  await lettering(sharp), ...chunks]);
writeFileSync(output, pack);
// Keep all 45 palettes per head on disk. Fixed-size RGB5551 pages let the
// host seek straight to the active hunter and read just 32 KiB per change.
for (const stem of playerPaths) {
  const pages=await Promise.all(Array.from({length:45},async (_,i)=>{
    const file=stem+Math.floor(i/15)+Math.floor(i/5)%3+i%5+'.png';
    const {data,info}=await sharp(file).toColourspace('srgb').ensureAlpha().raw().toBuffer({resolveWithObject:true});
    if (info.width!==128 || info.height!==128) throw Error('Unexpected hunter texture: '+file);
    const page=new Uint16Array(128*128);
    for(let j=0;j<page.length;j++) {
      const k=j*4;
      page[j]=(data[k]>>3) | (data[k+1]>>3)<<5 | (data[k+2]>>3)<<10 | (data[k+3]>>7)<<15;
    }
    return Buffer.from(page.buffer);
  }));
  appendFileSync(output,Buffer.concat(pages));
}
console.log(output, chunks.length, 'meshes,', pack.length, 'bytes');
