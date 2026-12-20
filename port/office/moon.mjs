// The lunar observation deck and resistance base are story-only rooms.
// Build walkable-scale sets from the same metal, star and planet textures
// as the adjoining stages. The camera faces -Z with the hunter at (0,0,0).
import { readFileSync } from 'node:fs';
import { join } from 'node:path';

export async function moonRoom(T,add,root,id,deck) {
  for (const [tex,{xyz,uv,rgb,idx}] of moonGeometry(T,deck))
    await add(id,xyz,uv,rgb,idx,1,0,tex?readFileSync(join(root,tex+'.png')):null);
}

export function moonGeometry(T,deck) {
  const batches=new Map();
  const station='tower_7/s087_na1/lndmd/s08_';
  const base='arca_b/s06b_sa1/lndmd/s06_0_';
  function put(g,tex,color,x,y,z,yaw=0,u=1,v=1) {
    if (!batches.has(tex)) batches.set(tex,{xyz:[],uv:[],rgb:[],idx:[]});
    const {xyz,uv,rgb,idx}=batches.get(tex);
    g.rotateY(yaw).translate(x,y,z);
    const a=g.attributes, off=rgb.length;
    for (let i=0;i<a.position.count;i++) {
      xyz.push(a.position.getX(i),a.position.getY(i),a.position.getZ(i));
      uv.push(a.uv.getX(i)*u,(1-a.uv.getY(i))*v);
      const light=.86+.14*a.normal.getY(i)+.06*a.normal.getZ(i)-.12*a.normal.getX(i);
      const c=shift=>Math.min(255,Math.round((color>>shift&255)*light));
      rgb.push(c(16)<<16|c(8)<<8|c(0));
    }
    for(const i of g.index.array) idx.push(off+i);
  }
  function box(tex,c,x,y,z,w,h,d,yaw=0,u=1,v=1) {
    put(new T.BoxGeometry(w,h,d),tex,c,x,y,z,yaw,u,v);
  }
  const metal=deck?station+'1_en02':base+'bwal02';
  const floor=deck?station+'0_en05':base+'eyuk02';
  const dark=deck?0x374764:0x352939, light=deck?0x86eefa:0xffbe78;
  box(floor,deck?0xa4b9d1:0xa8949a,0,-.12,-1,20,.24,11,0,7,5);
  for(const sign of [-1,1]) {
    box('',dark,sign*2,.008,-1,.17,.016,11);
    box('',light,sign*2,.02,-1,.026,.012,11);
  }
  if (deck) {
    put(new T.PlaneGeometry(52,28),station+'0_sky70',0xffffff,0,4,-22,0,3,2);
    put(new T.PlaneGeometry(8,8),'shrine_a/s07a_sa1/lndmd/s07_1_earth',0xe5ffff,9.8,3,-16,0,.5,.5);
    put(new T.CylinderGeometry(2.8,3,.18,12),station+'0_en03',0xbdeef9,0,-.084,0);
    for (let i=-2;i<=2;i++) {
      const x=i*4.2;
      box(metal,0xa9bedb,x,.51,-5.35,4.2,1.02,.7);
      box('',light,x,.95,-4.98,3.65,.045,.04);
      box(metal,0x98a8be,x,4.9,-5.35,4.2,.44,.7);
      for(const sign of [-1,1]) {
        box(metal,0xb9c6d0,x+sign*2.04,2.35,-5.35,.19,4.7,.55);
        box(metal,0xbccee3,x+sign*1.9,.95,-5.15,.5,1.9,.75);
        box('',0xffca56,x+sign*1.9,1.8,-4.76,.48,.09,.06);
      }
    }
  } else {
    box(metal,0xafa3b2,0,2.5,-5.6,20,5,.6,0,6);
    box(base+'ekaid1',0xb6a9b9,0,4.55,-1,20,.38,11,0,6,5);
    for (let i=-3;i<=3;i++) {
      const x=i*2.65;
      box(base+'bwal04',0xa59195,x,1.8,-5.15,2.6,3.6,.2);
      box(metal,0x776e80,x+1.32,2,-4.9,.22,4,.4);
      box('',light,x,3.45,-4.97,1.2,.055,.06);
    }
    for(const s of [-1,1]) {
      box(base+'bdoo06',0xe0bfa1,s*4.85,1.35,-4.65,2.2,2.7,.65);
      box(metal,0x887382,s*2.3,1.65,-4.67,.52,3.3,.51);
      for(let j=0;j<4;j++) box('',j===1?light:0x71cdac,s*2.3,1.6+j*.16,-4.39,.32,.042,.05);
      box(metal,0xa899a6,s*2.96,.46,-2.6,.94,.92,.97,s*.52);
      box(floor,0x726373,s*2.96,1.05,-2.23,.96,.86,.21,s*.52);
    }
    box(base+'eyuk04',0x987e8c,0,.4,-3.42,4.35,.8,1.42,0,3);
    box(metal,0xb29aa1,0,.87,-3.42,4.65,.15,1.66,0,3);
    box('',0x91d9bb,0,.79,-2.58,3.3,.035,.035);
    put(new T.CylinderGeometry(.64,.78,.1,12),'',dark,0,.994,-3.42);
    put(new T.CylinderGeometry(.57,.57,.04,12),'',0x86f0c8,0,1.056,-3.42);
  }
  return batches;
}
