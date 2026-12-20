// Each track uses 32 samples. The host loops walks, and holds the
// final sample for one-shot moves. The battle still owns the intro.
import {readFileSync} from 'node:fs';
import {join} from 'node:path';

async function sampleCreature(T,glb,add,assets,id,stem,suffix,scale,loop=false) {
  const {scene,animations}=await glb(join(assets,'enemies',stem+'.glb'));
  const clip=animations.find(c=>c.name.endsWith(suffix));
  if (!clip) throw Error('Missing '+stem+' '+suffix);
  const mixer = new T.AnimationMixer(scene);
  const motion = mixer.clipAction(clip).setLoop(T.LoopOnce,1).play();
  motion.clampWhenFinished = true;
  const parts=[];
  scene.traverse(mesh=>{
    if (!mesh.isMesh) return;
    // The source primitives share a vertex buffer. Keep only the vertices
    // actually used by each material when sampling the rig.
    const indices=mesh.geometry.index.array, used=[...new Set(indices)];
    const remap=new Map(used.map((n,i)=>[n,i]));
    parts.push({mesh,used,idx:Array.from(indices,n=>remap.get(n)),xyz:[]});
  });
  const v=new T.Vector3();
  for (let i=0;i<32;i++) {
    mixer.setTime(clip.duration*i/(loop?32:31));
    scene.updateMatrixWorld(true);
    for (const {mesh,used,xyz} of parts) {
      mesh.skeleton.update();
      for (const k of used) {
        mesh.getVertexPosition(k,v).applyMatrix4(mesh.matrixWorld);
        xyz.push(v.x*scale,v.y*scale,v.z*scale);
      }
    }
  }
  for (const {mesh,used,xyz,idx} of parts) {
    const {uv}=mesh.geometry.attributes;
    const tex=mesh.material.map?.image?.bytes;
    if (!tex) throw Error('Missing texture for '+stem);
    await add(id,xyz,used.flatMap(k=>[uv.getX(k),uv.getY(k)]),
              used.map(()=>0xffffff),idx,32,0,tex);
  }

}

export async function arenaMotions(T,glb,add,assets,first) {
  await sampleCreature(T,glb,add,assets,first,'boss_dragon/boss_dragon','_gld2claw',.55);
  const {xyz,uv,rgb,idx}=tentacle(T);
  const atlas=readFileSync(join(assets,'enemies/boss_octopus/parts/z_002_tt/tentacle_04.png'));
  await add(first+1,xyz,uv,rgb,idx,32,0,atlas);

  const gorilla='gorilla/gorilla';
  await sampleCreature(T,glb,add,assets,first+2,gorilla,'_wat',.76,true);
  await sampleCreature(T,glb,add,assets,first+3,gorilla,'_wlk',.76,true);
  await sampleCreature(T,glb,add,assets,first+4,gorilla,'_stt',.76);
}

export function tentacle(T) {
  const v=new T.Vector3();
  // A single arm breaks the water. Sweep a tapered octagonal cross
  // section along the arc, feeding the tip forward from below the water
  // instead of scaling it. The last bend crosses the ground by the boot.
  const path=new T.CatmullRomCurve3([
    [-2.74,-.55,-1.57],[-2.65,.73,-1.42],[-2.31,1.62,-1.14],
    [-1.88,1.49,-.70],[-1.76,.68,-.11],[-1.64,.25,.70],
    [-1.30,.16,1.13],[-.91,.16,1.09],[-.83,.17,.84]
  ].map(p=>new T.Vector3(...p)));
  const xyz=[],uv=[],rgb=[],idx=[],rings=24;
  const normal=new T.Vector3(),binormal=new T.Vector3(),tangent=new T.Vector3();
  for(let frame=0;frame<32;frame++) {
    // Duplicate ring 20 at the texture boundary.
    for(let row=0;row<=rings+1;row++) {
      const tip=row>20;
      const i=tip ? row-1 : row;
      const u=i/rings, t=Math.max(0,frame/31+u-1);
      const p=path.getPointAt(t);
      path.getTangentAt(t,tangent);
      // Carry the local frame around the bend without a twist at the tip.
      if (!i) normal.set(0,0,1).cross(tangent);
      normal.addScaledVector(tangent,-normal.dot(tangent)).normalize();
      binormal.crossVectors(tangent,normal);
      const radius=i===rings ? .004 : .28-.20*u*u+(i===20 ? .035 : 0);
      for(let j=0;j<8;j++) {
        // The atlas has a ridged violet shaft and dark armoured tip.
        for(let k=0;k<2;k++) {
          const a=(j+k+2)*Math.PI/4;
          v.copy(p).addScaledVector(normal,radius*Math.cos(a)).addScaledVector(binormal,radius*Math.sin(a));
          xyz.push(v.x,v.y,v.z);
          if(frame) continue;
          const shade=Math.round(208+43*Math.sin(a));
          rgb.push(shade*0x010101);
          uv.push((tip ? 3+(j+k)*7 : 66+3*i)/128,
                  (tip ? 3+(i-20)*14 : 46+(j+k)*4)/128);
          if(i<rings && row!==20 && !k) {
            const a=row*16+j*2;
            idx.push(a,a+1,a+16,a+1,a+17,a+16);
          }
        }
      }
    }
  }
  return {xyz,uv,rgb,idx};
}
