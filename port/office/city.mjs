import { readFileSync } from 'node:fs';
import { fields } from './fields.mjs';
import { moonRoom } from './moon.mjs';

// Each conversation uses its playable stage, with +Z toward the camera
// and the floor at height zero.
const eyeX=1.28003, eyeZ=4.81958;
const distance=Math.hypot(eyeX,eyeZ);
export const camera={y:2.02002,z:distance,tilt:Math.atan2(.52002,distance),zoom:1.23793};
export async function bakeStoryStages(T, glb, add, root, sharp) {
  const locations = [
    // ov004, s00e_sa1. Keep the actual entrance spawn as our origin.
    // The eye is at (-6.59668, 2.02002, 62.78174), looking at the hunter.
    [19, 'city_e/s00e_sa1/lndmd/s00e_sa1_m', -7.87671, 0, 57.96216, Math.atan2(eyeX,eyeZ)],
    [20, 'city_e/s00e_sa2/lndmd/s00e_sa2_m', -3.7, -10.67, 116.6, .64],
    // ov004 after st01h_ev01: (0,0,13) relative to the floor medallion.
    [80, 'city_e/s00e_sa2/lndmd/s00e_sa2_m', 0, -10.666, 121.72+13, Math.atan2(1.28198,4.80859)],
    ...fields.map(({path,x,z,yaw},i)=>[81+i,path,x,0,z,yaw]),
  ];
  for (const [id, path, x, y, z, yaw] of locations) {
    if (!path) {
      await moonRoom(T,add,root,id,fields[id-81].bg===51);
      continue;
    }
    const {scene} = await glb(root + '/' + path + '.glb');
    if (path.startsWith('wetlands_z/')) {
      // The Octo Diablo arena only contains the pier. The water, boat,
      // shore and sky all live in the companion scene.
      const sky=await glb(root+'/wetlands_z/s02z_na1/lndmd/skybox/o0s_zsky.glb');
      scene.add(sky.scene);
    }
    scene.updateMatrixWorld(true);
    const meshes = [];
    scene.traverse(o => { if (o.isMesh) meshes.push(o); });
    const cs=Math.cos(yaw), sn=Math.sin(yaw);
    let count=0;
    if (id===80) {
      // The Guild uses a mirrored mural beyond the stairs in this view.
      // Godot joins the teleporter chamber here instead. Keep the hall
      // and close its far end with the supplied, textured back wall.
      const xyz=[], uv=[], rgb=[];
      for (const dx of [-27.5,0,27.5]) {
        const dz=-66.5-13;
        for (const h of [-2.5,27]) {
          xyz.push(dx*cs-dz*sn,h,dx*sn+dz*cs);
          uv.push(dx===0?1:0,h>0?0:1);
          rgb.push(h>0?0xf7ffd6:0xffffff);
        }
      }
      await add(id,xyz,uv,rgb,[0,1,2,1,3,2,2,3,4,3,5,4],1,0,
        readFileSync(root+'/city_e/s00e_sa2/lndmd/s00_0_back00.png'));
      count+=4;
    }
    for (const mesh of meshes) {
      const {map, name} = mesh.material;
      // Exclude the Godot-only cloud/shadow passes and hidden collision faces.
      if (!map || name.startsWith('1_wave')) continue;
      if (id===80 && (name.endsWith('.001') || name==='Material__74_COLOR_0')) continue;
      const g=mesh.geometry, verts=[], pos=new T.Vector3(), col=new T.Color();
      const {position, uv, color}=g.attributes;
      mesh.skeleton?.update();
      for (let i=0; i<position.count; ++i) {
        mesh.getVertexPosition(i, pos).applyMatrix4(mesh.matrixWorld);
        const dx=pos.x-x, dz=pos.z-z;
        if (color) col.fromBufferAttribute(color,i).convertLinearToSRGB();
        verts.push([dx*cs-dz*sn,pos.y-y,dx*sn+dz*cs,uv.getX(i),uv.getY(i),col.r,col.g,col.b]);
      }
      const xyz=[], uvs=[], rgb=[], idx=[];
      const emit=v=>{
        xyz.push(v[0],v[1],v[2]);
        uvs.push(v[3],v[4]);
        const light=f=>Math.round(255*Math.min(1, id===20 ? .14+.93*f : f));
        rgb.push(light(v[5])<<16 | light(v[6])<<8 | light(v[7]));
      };
      // A few pavement triangles extend behind the camera. Clip the
      // geometry once here so the runtime keeps the whole visible floor.
      // Clip in the direction of the tilted field camera. A vertical
      // cut leaves the top corners of tall sky meshes behind the eye.
      const slope=id>=81?Math.tan(Math.PI/16):0;
      const depth=v=>4.5-v[2]-v[1]*slope;
      for (let i=0;i<g.index.count;i+=3) {
        const tri=[0,1,2].map(j=>verts[g.index.getX(i+j)]);
        // Keep the skyline behind the waterwheel, over 160 units away.
        if (tri.some(v=>Math.abs(v[1])>200) || tri.every(v=>v[2]<(id===19 || id>=81?-190:-80))) continue;
        const start=rgb.length;
        let prev=tri[2];
        for (const v of tri) {
          if ((depth(v)>=0)!=(depth(prev)>=0)) {
            const t=depth(v)/(depth(v)-depth(prev));
            emit(v.map((n,k)=>n+t*(prev[k]-n)));
          }
          if (depth(v)>=0) emit(v);
          prev=v;
        }
        for (let j=start+2;j<rgb.length;++j) idx.push(start,j-1,j);
      }
      if (idx.length) {
        let texture=map.image.bytes;
        // The renderer repeats in both axes. Bake a full period of
        // mirrored textures, including floors mirrored in both S and T.
        if (id>=81 && (map.wrapS===T.MirroredRepeatWrapping || map.wrapT===T.MirroredRepeatWrapping)) {
          const img=sharp(texture);
          const {width,height}=await img.metadata();
          const right=map.wrapS===T.MirroredRepeatWrapping?width:0;
          const bottom=map.wrapT===T.MirroredRepeatWrapping?height:0;
          texture=await img.extend({right,bottom,extendWith:'mirror'}).png().toBuffer();
          for (let j=0;j<uvs.length;j+=2) {
            if (right) uvs[j]*=.5;
            if (bottom) uvs[j+1]*=.5;
          }
        }
        await add(id,xyz,uvs,rgb,idx,1,0,texture);
        count+=idx.length/3;
      }
    }
    console.log(path, count, 'triangles');
  }
}
