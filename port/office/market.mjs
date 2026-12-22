// The Godot stage has the cart and pavement. Sample the separate actors
// and moving props from ov004 during an isolated Human character creation.
// Undo the GX perspective using clip W (eye depth) and the spawn camera.
// The resulting meshes share the stage's coordinates and depth buffer.
export async function addMarketActors(bytes, sharp, add, camera) {
  let i=0, frame;
  const word=()=>{ const v=bytes.readUInt32LE(i); i+=4; return v; };
  const groups=new Map();
  while (i<bytes.length) {
    const n=word();
    if (n<2) {
      const slot=word();
      if (slot>=16 || groups.has(slot)!==Boolean(n)) throw Error('Invalid market material');
      if (!n) {
        const width=word(), height=word();
        if (width>128 || height>128 || !width || !height) throw Error('Invalid market texture');
        const pixels=bytes.subarray(i,i+width*height*4);
        i+=pixels.length;
        groups.set(slot,{width,height,pixels,frames:[]});
      }
      frame=[];
      groups.get(slot).frames.push(frame);
    } else {
      if (!frame || n!==3) throw Error('Invalid market triangle');
      for (let j=0;j<n;j++,i+=36) {
        const f=k=>bytes.readFloatLE(i+k*4);
        const depth=f(3), x=f(0)/(.75*2*camera.zoom), y=f(1)/(2*camera.zoom);
        const cs=Math.cos(camera.tilt), sn=Math.sin(camera.tilt);
        frame.push([x,camera.y+y*cs-depth*sn,camera.z-y*sn-depth*cs,
          f(4),f(5),Math.round(f(6)*255)<<16 | Math.round(f(7)*255)<<8 | Math.round(f(8)*255)]);
      }
    }
  }
  if (groups.size!==16) throw Error('Incomplete city visit. Rerun sample_market.sh.');
  // Order matches sample_market.h. The last five meshes use each of
  // the five starter Mag colors. Slot 73 accepts the player's own skin.
  const ids=[19,19,19,72,72,72,72,19,74,74,73,75,76,77,78,79];
  for (const [slot,{width,height,pixels,frames}] of groups) {
    const id=ids[slot];
    const pose=frames.at(-1), n=pose.length;
    if (frames.length<16 || !n || frames.some(f=>f.length!==n)) throw Error('Incomplete market animation');
    let img=sharp(pixels,{raw:{width,height,channels:4}});
    const uv=[], rgb=[], idx=[];
    for (const [,,,u,v,color] of pose) {
      uv.push(u/width, v/height);
      rgb.push(color);
      idx.push(idx.length);
    }
    // The wheel is four mirrored quadrants of a single texture.
    if (slot===7) {
      img=img.extend({left:width,top:height,right:0,bottom:0,extendWith:'mirror'});
      for (let j=0;j<uv.length;j++) uv[j]=(uv[j]+1)*.5;
    }
    const xyz=[];
    // Ping-pong a settled portion of each idle to close the animation.
    const clip=id===19 || id===74 ? [pose] : frames.slice(-16);
    for (const f of clip.concat(clip.slice(1,-1).reverse())) {
      for (const [x,y,z] of f) xyz.push(x,y,z);
    }
    await add(id,xyz,uv,rgb,idx,xyz.length/(3*n),0,await img.png().toBuffer());
  }
}
