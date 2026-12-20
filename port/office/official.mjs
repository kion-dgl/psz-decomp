// A self-contained low-poly civic official for the stock pack. All parts
// are made from primitives, with independent seated and standing poses.
export function official(T,seated) {
  const mesh=[],xyz=[],uv=[],rgb=[],idx=[];
  const rose=0xe38374, dark=0x753f49,blue=0x393c64,ivory=0xfff8ed,skin=0xd99058,
        gold=0xf6bb44,hair=0x3c2831,ink=0x251e28;
  const v=new T.Vector3(),normal=new T.Vector3();
  function part(g,x,y,z,c,group=0,roll=0,pitch=0) {
    g.rotateZ(roll).rotateX(pitch).translate(x,y,z);
    const a=g.attributes, start=rgb.length;
    for(let i=0;i<a.position.count;i++) {
      v.fromBufferAttribute(a.position,i);
      normal.fromBufferAttribute(a.normal,i);
      const f=.87+.24*normal.y+.11*normal.z-.10*normal.x;
      const t=k=>Math.min(255,Math.round((c>>k&255)*f));
      rgb.push(t(16)<<16|t(8)<<8|t(0)); uv.push(0,0);
      mesh.push([v.x,v.y,v.z,group]);
    }
    for(const k of g.index.array) idx.push(start+k);
  }
  function oval(x,y,z,w,h,d,c,group=0,r=0) {
    part(new T.SphereGeometry(1,10,7).scale(w,h,d),x,y,z,c,group,r);
  }
  function tube(x,y,z,base,top,h,c,group=0,r=0,a=0) {
    part(new T.CylinderGeometry(top,base,h,9),x,y,z,c,group,r,a);
  }
  const hip=seated?.66:.89;
  for(const s of [-1,1]){
    if(seated)tube(.15*s,.61,.22,.115,.15,.48,0xaaa4aa,0,0,-Math.PI/2);
    else tube(.16*s,.725,0,.118,.155,.44,0xb2aeb1,0,.13*s);
    tube(.18*s,.315,seated?.41:0,.084,.127,.46,0x333540);
    oval(.18*s,.086,seated?.48:.058,.117,.085,.194,ink);
  }
  oval(0,hip+.044,0,.315,.14,.215,blue,1);
  oval(0,hip+.33,0,.352,.384,.26,rose,1);
  tube(0,hip+.19,0,.319,.317,.23,rose,1);
  oval(0,hip+.12,.312,.084,.062,.028,gold,1);
  oval(0,hip+.526,.188,.141,.15,.062,ivory,1);
  oval(0,hip+.46,.255,.042,.065,.018,blue,1);
  for(const s of [-1,1]){
    oval(s*.135,hip+.494,.218,.053,.175,.036,0xffa090,1,-s*.66);
    for(const y of [.20,.29,.38])oval(s*(.143-y*.088),hip+y,.304-y*.12,.021,.022,.016,gold,1);
    oval(.32*s,hip+.535,0,.118,.071,.145,blue,1);
    oval(.332*s,hip+.578,.072,.03,.024,.038,gold,1);
    tube(.389*s,hip+.37,.026,.106,.124,.357,rose,1,s*.37,-.18);
    if(seated) {
      tube(.376*s,hip+.25,.195,.088,.105,.384,blue,3,s*.30,-1.05);
      tube(.288*s,hip+.335,.36,.10,.105,.096,dark,3,s*.30,-1.05);
      oval(.215*s,hip+.407,.484,.11,.069,.136,ivory,3);
    } else {
      tube(.435*s,hip+.092,.093,.092,.107,.275,blue,3,-s*.09,-.31);
      tube(.42*s,hip+.027,.12,.097,.097,.023,gold,3,-s*.09,-.31);
      oval(.414*s,hip-.102,.154,.074,.113,.084,ivory,3);
    }
  }
  const h=hip+.786;
  tube(0,h-.181,0,.109,.124,.14,skin,2);
  oval(0,h,-.038,.204,.226,.185,hair,2);
  oval(0,h-.016,.03,.193,.206,.173,skin,2);
  oval(0,h-.103,.065,.167,.114,.132,skin,2);
  oval(0,h+.146,-.022,.184,.079,.166,hair,2);
  oval(-.052,h+.141,.126,.036,.085,.026,hair,2,-.80);
  for(const s of [-1,1]){
    oval(s*.19,h-.017,-.011,.038,.07,.043,skin,2);
    oval(s*.17,h-.004,.065,.032,.105,.045,hair,2,-.22*s);
    oval(s*.079,h+.025,.184,.074,.019,.013,hair,2,s*.15);
    oval(s*.078,h-.015,.189,.043,.017,.009,ivory,2);
    oval(s*.073,h-.013,.197,.013,.016,.009,ink,2);
    oval(s*.087,h-.099,.191,.083,.022,.018,hair,2,s*.119);
    oval(s*.158,h-.085,.174,.036,.012,.016,hair,2,s*.59);
  }
  oval(0,h-.048,.207,.044,.047,.046,0xe39c5b,2);
  oval(0,h-.145,.189,.043,.008,.012,ink,4);
  for (let frame=0;frame<32;frame++) {
    const talk=frame>=16,t=frame*Math.PI/8,breath=.008*Math.sin(t),
          nod=talk?.075*Math.sin(t*2)-.015:.022*Math.sin(t);
    for(let [x,y,z,group] of mesh) {
      if(group===2 || group===4) {
        const u=y-h;
        y=h+u*Math.cos(nod)-z*Math.sin(nod);
        z=z*Math.cos(nod)+u*Math.sin(nod);
        if(group===4)y-=talk?.013*(1+Math.sin(5*t)):0;
      }
      if(group===3 && x<0 && talk && seated)y+=.055*(1-Math.cos(t));
      if(group)y+=breath;
      xyz.push(x,y,z);
    }
  }
  return {xyz,uv,rgb,idx};
}
