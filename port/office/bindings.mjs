// Project the actual 3D bindings onto a recessed panel. The shelf edges,
// dividers, projecting cornices and sliding ladders stay in the game mesh.
export function bindings(T, width, height, seed) {
  const volumes = [];
  function random() { seed=seed*16807%2147483647; return seed/2147483647; }
  const cloth=[0x9f4728,0xd69750,0x91422a,0xc48041,0xe3b871,0xac6431,0xd6a45f,0x885834,0x64624b];
  const gap=height/6;
  for (let j=0;j<6;j++) {
    let x=-width/2+.06;
    while (x<width/2-.16) {
      const h=gap*(.55+random()*.24), w=.124+random()*.15;
      const tint=cloth[Math.floor(random()*cloth.length)];
      const editions=1+Math.floor(random()*4);
      if (x+w>width/2-.04) break;
      for(let k=0;k<editions && x+w<width/2-.04;k++) {
        const cx=x+w*.5, base=j*gap+(j===3?.15:.06), z=.255+random()*.025;
        const spine=(y,dy,bump,c)=>{
          const shape=new T.CylinderGeometry(1,1,dy,12,1,false,Math.PI*1.5,Math.PI);
          volumes.push([shape.scale(w*.48+bump,1,.052+bump),cx,base+h*y,z,c]);
        };
        volumes.push([new T.BoxGeometry(w*.96,h,.33),cx,base+h*.5,z-.165,tint]);
        spine(.5,h,0,tint);
        for(const t of [.105,.17,.856,.90]) spine(t,.014,.004,0xe9bd6d);
        if (random()<.62) {
          spine(.64,.13,.004,0xd4a765);
          spine(.64,.09,.006,0xffe2a1);
          for(const t of [.613,.65])
            volumes.push([new T.BoxGeometry(w*.54,.012,.008),cx,base+h*t,z+.059,0x97633d]);
        }
        x+=w;
      }
    }
  }
  return volumes;
}

export async function projectBooks(sharp, volumes, width, height) {
  const w=512,h=1024;
  const pixels=Buffer.alloc(w*h*3), depth=new Float32Array(w*h);
  // Orthographic projection in the local coordinates of one bookcase.
  for (const [g,ox,oy,oz,rgb] of volumes) {
    const p=g.attributes.position,n=g.attributes.normal;
    const v=Array.from({length:p.count},(_,i)=>[
      w*(.5+(p.getX(i)+ox)/width),h*(1-(p.getY(i)+oy)/height),p.getZ(i)+oz,
      .67+.22*n.getZ(i)-.20*n.getX(i)+.24*n.getY(i)
    ]);
    const ids=g.index.array;
    for(let k=0;k<ids.length;k+=3) {
      const a=v[ids[k]],b=v[ids[k+1]],c=v[ids[k+2]];
      const bx=b[0]-a[0],by=b[1]-a[1],cx=c[0]-a[0],cy=c[1]-a[1],det=bx*cy-cx*by;
      if (det>-.00001) continue;
      const x0=Math.max(0,Math.floor(Math.min(a[0],b[0],c[0]))),x1=Math.min(w,Math.ceil(Math.max(a[0],b[0],c[0])));
      const y0=Math.max(0,Math.floor(Math.min(a[1],b[1],c[1]))),y1=Math.min(h,Math.ceil(Math.max(a[1],b[1],c[1])));
      for (let y=y0;y<y1;y++) for (let x=x0;x<x1;x++) {
        const dx=x+.5-a[0], dy=y+.5-a[1], u=(dx*cy-dy*cx)/det, t=(dy*bx-dx*by)/det, s=1-u-t;
        if (s<0 || u<0 || t<0) continue;
        const idx=y*w+x, z=s*a[2]+u*b[2]+t*c[2];
        if(z<=depth[idx]) continue;
        depth[idx]=z;
        const light=s*a[3]+u*b[3]+t*c[3];
        for(let i=0;i<3;i++) pixels[3*idx+i]=Math.min(255,light*((rgb>>(16-i*8))&255));
      }
    }
  }
  for (let y=0;y<h;y++) for(let x=0;x<w;x++) {
    const idx=y*w+x, dy=(h-y)*6/h%1;
    const edge=Math.min(x,w-1-x);
    const shade=(1-.48*Math.exp(-edge/21))*(1-.55*Math.exp(-dy*11)-.52*Math.exp((dy-1)*6));
    for(let i=0;i<3;i++) pixels[3*idx+i]=shade*(depth[idx] ? pixels[3*idx+i]:[81,43,23][i]);
  }
  return sharp(pixels,{raw:{width:w,height:h,channels:3}}).resize(256,512).png().toBuffer();
}
