// Dairon's study. Coordinates in metres, the player enters from +Z.
// The high detail version models every book. The game version projects the
// bindings onto four textured panels and simplifies the turned woodwork.
import { bindings, projectBooks } from './bindings.mjs';
import { readFileSync } from 'node:fs';

export async function buildLibrary(T,sharp,high=false) {
  const panels=[];
  const xyz=[], uv=[], color=[], indices=[];
  const {cos,sin,PI}=Math, tau=2*PI;
  const wood=0x935220, walnut=0x6e3b19, edge=0xb37634, gilt=0xedb650;
  const ivory=0xffedbe, green=0x347457;
  const p=new T.Vector3(), n=new T.Vector3();
  let origin=new T.Matrix4();
  function place(x=0,y=0,z=0,rot=0) { origin.makeRotationY(rot).setPosition(x,y,z); }
  function mesh(g,x,y,z,c,rx=0,ry=0,rz=0,lit=true) {
    const off=color.length;
    const m=new T.Matrix4().makeRotationFromEuler(new T.Euler(rx,ry,rz)).setPosition(x,y,z).premultiply(origin);
    for (let i=0;i<g.attributes.position.count;i++) {
      p.fromBufferAttribute(g.attributes.position,i).applyMatrix4(m);
      n.fromBufferAttribute(g.attributes.normal,i).transformDirection(m);
      const shine=1/(1+.13*(p.x*p.x+(p.y-4.7)**2+(p.z+6.5)**2));
      const light=lit ? .78 + n.y*.25 + n.z*.09 - n.x*.15 + shine*.26 : 1;
      const chan=(shift,warmth)=>Math.max(0,Math.min(255,Math.round(((c>>shift)&255)*light*warmth)));
      color.push(chan(16,1)<<16|chan(8,.99)<<8|chan(0,.97));
      xyz.push(p.x,p.y,p.z);
      uv.push(0,0);
    }
    for (const i of g.index.array) indices.push(off+i);
  }
  function panel(w,h,y,z,tex) {
    const g=new T.PlaneGeometry(w,h).translate(0,y,z).applyMatrix4(origin);
    panels.push({ xyz:Array.from(g.attributes.position.array), uv:[0,0,1,0,0,1,1,1],
                  color:Array(4).fill(0xffffff), indices:Array.from(g.index.array), tex });
  }
  function box(x,y,z,w,h,d,c,rx=0,ry=0,rz=0) {
    mesh(new T.BoxGeometry(w,h,d),x,y,z,c,rx,ry,rz);
  }
  function turn(x,y,z,profile,c,sides=10) {
    mesh(new T.LatheGeometry(profile.map(([r,h])=>new T.Vector2(r,h)),high?sides*3:sides),x,y,z,c);
  }
  function rod(x,y,z,r,h,c,seg=6) { mesh(new T.CylinderGeometry(r,r,h,high?24:seg),x,y,z,c); }
  function ring(r,d,c,depth=0) {
    mesh(new T.TorusGeometry(r,d,high?12:5,high?96:40),0,0,depth,c);
  }


  // Marble lobby, inlaid runner, and a deep limestone fascia below the gallery.
  box(0,-.07,3,16,.10,13,0x927a63);
  for (let i=-7;i<7;i++) for (let j=-2;j<8;j++)
    box(i+.5,-.023,j+.5,.987,.046,.987, (i+j)%2 ? 0xdac69c:0xe7d7ae);
  for(let i=0;i<8;i++) {
    const z=.75+i*.82;
    box(0,.01,z,3.44,.02,.82,0x692633);
    box(0,.022,z,3.23,.01,.82,0xa73d37);
    for (const x of [-1.56,-1.46,1.46,1.56]) box(x,.031,z,.035,.01,.82,gilt);
  }
  for (const sign of [-1,1]) {
    for(let z=.72;z<6.8;z+=.48) box(sign*1.32,.035,z,.08,.01,.08,0xe29953,0,PI/4);
  }
  box(0,.58,-5.2,16,1.16,6.45,0xd2c1a0);
  box(0,1.15,-5.2,16,.10,6.56,0xecd6ac);
  for(const s of [-1,1]) {
    for(const y of [.16,.87,1.04])
      box(4.58*s,y,-1.93,5.18,.09,.19,y===.87?0xb49d7e:0xffedc5);
    for(let i=0;i<7;i++) {
      const x=s*(2.45+i*.76);
      box(x,.51,-1.96,.36,.36,.05,0xb4a080,0,0,PI/4);
      box(x,.51,-1.925,.26,.26,.035,0xe6d6b7,0,0,PI/4);
    }
  }
  for(let i=0;i<6;i++) {
    const y=.20*(i+1), z=.20-i*.4;
    box(0,(y-.04)/2,z,4.04,y-.04,.4,0xb5a388);
    box(0,y-.03,z+.015,4.1,.06,.43,0xffdfb2);
    box(0,y-.073,z+.204,4.04,.027,.016,0x927859);
  }
  // Turned spindles with square shoes, brass collars, and chamfered caps.
  function spindle(x,y,z,h) {
    const profile=[[.073,0],[.073,.08],[.048,.12],[.045,.21],[.095,.34],
      [.093,.41],[.055,.52],[.041,.7],[.073,.78],[.073,.83]];
    const shape=high?profile:[profile[0],profile[2],profile[4],profile[6],profile[8]];
    turn(x,y,z,shape.map(([r,t])=>[r,h*t/.83]),wood,6);
    box(x,y+.06,z,.16,.12,.16,walnut);
    rod(x,y+h*.79,z,.059,.04,edge);
  }
  for (const s of [-1,1]) {
    const x=s*2.09;
    for(let i=0;i<15;i++) spindle(x+s*(.29+i*.286),1.22,-1.87,.82);
    for (const [y,h,col] of [[1.27,.11,walnut],[2.02,.14,wood],[2.105,.045,edge]])
      box(4.27*s,y,-1.87,4.4,h,.21,col);
    for(let i=0;i<6;i++) spindle(x,.2+i*.2,.15-i*.4,.80);
    for (const [y,h,c] of [[1.50,.19,wood],[1.596,.04,edge],[.80,.12,walnut]])
      box(x,y,-.77,.23,h,2.73,c,Math.atan(.5));
    for (const [z,y] of [[.44,0],[-1.92,1.20]]) {
      box(x,y+.47,z,.29,.94,.29,wood);
      box(x,y+.95,z,.355,.09,.355,edge);
      box(x,y+.83,z,.31,.045,.31,gilt);
    }
  }

  // Tall recessed glazing with a horseshoe sill and an eight-point solar seal.
  place(0,4.64,-7.05);
  box(0,0,-.3,6,8,.38,0xc8cf8e);
  for (const s of [-1,1]) {
    box(2.03*s,-.3,-.04,.18,6.5,.13,0xd4b25f);
    for(let j=0;j<13;j++) box(2.03*s,-3+j*.48,.05,.12,.12,.05,0xf6d27c,0,0,.785);
    box(1.9*s,1.7,.06,.09,3.7,.15,ivory);
  }
  box(0,1.63,0,3.8,3.55,.1,0x238ea2);
  box(0,1.6,.09,.095,3.58,.08,ivory);
  // The whole stained-glass illustration fits on two triangles.
  const glass=await sharp(readFileSync(new URL('./glass.svg',import.meta.url)))
    .resize(high ? 512:256).png().toBuffer();
  panel(3.86,3.86,0,.135,glass);
  ring(1.93,.063,ivory,.155);
  ring(1.995,.023,gilt,.115);
  place();
  for (const s of [-1,1]) {
    const x=s*2.57;
    turn(x,1.2,-6.6,[[.57,0],[.57,.16],[.49,.24],[.49,.35],[.4,.41],
         [.37,6.26],[.53,6.34],[.53,6.51],[.62,6.57]],0xe8d9ae,28);
    for (let j=0;j<16;j++) {
      const a=tau*j/16;
      rod(x+.385*cos(a),4.53,-6.6+.385*sin(a),.073,5.91,ivory);
    }
  }

  // Two angled bays on each side of the sun, two cases tall. A deep
  // intermediate cornice separates the upper and lower library.
  for (const s of [-1,1]) for(let bay=0;bay<2;bay++) {
    const w=bay?2.98:2.82, h=6.48;
    place(s*(bay?6.19:4.26),1.2,bay?-3.90:-5.98,-s*(bay?.98:.52));
    box(0,3.45,-.36,w+.3,6.9,.48,0x4a2514);
    const books=bindings(T,w,h,1543+bay*32+s*91);
    if(high) {
      for(const [g,x,y,z,c] of books) mesh(g,x,y+.21,z,c);
    } else {
      panel(w,h,h*.5+.21,.29,await projectBooks(sharp,books,w,h));
    }
    for (const x of [-w/2,w/2]) {
      box(x,3.45,.12,.17,6.9,.52,walnut);
      box(x,3.45,.40,.064,6.9,.04,edge);
    }
    for (let j=0;j<=6;j++) {
      const y=.21+j*h/6;
      if (j%3===0) {
        box(0,y,.15,w+.23,.27,.84,wood);
        box(0,y+.134,.17,w+.28,.075,.91,edge);
        box(0,y+.045,.58,w+.06,.033,.044,gilt);
        box(0,y-.142,.17,w+.16,.066,.71,walnut);
      } else {
        box(0,y,.10,w,.11,.6,wood);
        box(0,y+.035,.41,w,.025,.03,edge);
      }
    }
    if (!bay) {
      const x=-.29*s;
      for(const dx of [-.31,.31]) box(x+dx,3.25,.97,.061,6.54,.076,gilt,.086);
      for(let y=.23;y<6.53;y+=.32) box(x,y,.97+(3.25-y)*.086,.64,.055,.062,gilt);
      box(0,6.46,.60,w,.07,.07,gilt);
    }
  }
  // The last bookcase meets a fluted pier, then a warm plaster side wall.
  for (const s of [-1,1]) {
    place(6.93*s,0,2.62,-s*PI/2);
    // Split long runs so the near plane never cuts away the entire wall.
    for (let k=-5;k<=5;k++) box(k,4,-.25,1,8.3,.46,0xe2d5ac);
    for(const [y,h,c] of [[.18,.36,walnut],[.38,.052,edge],[1.25,.12,wood],
                           [1.34,.062,gilt],[4.60,.18,ivory],[4.48,.04,gilt],[7.76,.26,ivory]])
      for(let k=-5;k<=5;k++) box(k,y,.033,1,h,.12,c);
    for(let i=0;i<4;i++) {
      const x=s*(-3.8+i*2.55);
      box(x,.82,.01,2.48,.84,.046,0xb0915e);
      box(x,.82,.038,2.3,.67,.045,0xd6c28d);
      for(const y of [1.78,4.03]) box(x,y,.01,1.9,.048,.046,0xc6ac73);
      for(const dx of [-.95,.95]) box(x+dx,2.91,.01,.039,2.28,.046,0xc6ac73);
      box(x,3,.04,.39,.39,.023,0xd5b671,0,0,PI/4);
      box(x,3,.063,.31,.31,.02,ivory,0,0,PI/4);
    }
    const x=-5.15*s;
    box(x,4,.14,1.00,8,.5,0xc6ad7f);
    for(let j=-3;j<=3;j++) rod(x+j*.118,4,.35,.075,8,ivory);
    for(const y of [.35,1.28,4.58,7.84]) box(x,y,.21,1.08,.16,.64,ivory);
  }
  // Roll-edged desk. Coordinates relative to Dairon's seated root.
  place(0,1.2,-4.9);
  box(0,.426,1.18,4.42,.852,1.06,wood);
  box(0,.85,1,4.7,.14,1.5,edge);
  box(0,.748,1,4.56,.065,1.49,walnut);
  box(0,.425,1.716,4.11,.50,.035,0x804217);
  box(0,.425,1.743,4.04,.435,.03,0xa86729);
  box(0,.108,1.18,4.55,.17,1.14,walnut);
  box(0,.927,.76,1.68,.014,.88,0x234840);
  box(0,.942,.87,.70,.009,.43,0xffeabc,0,-.08);
  // Chair, book stacks, rear console and two bottles.
  box(0,.96,-.35,1.11,1.13,.19,0x56371d);
  box(0,.96,-.245,1.03,1.06,.052,0x836344);
  box(0,.45,0,1.02,.12,.78,0x56371d);
  box(0,.415,-.72,3.7,.83,.58,wood);
  for(let j=0;j<2;j++) {
    const x=.81+.32*j;
    turn(x,.83,-.67,[[.119,0],[.119,.36],[.05,.44],[.05,.58],[.052,.59]],j?0x0d3440:0x194629,12);
    rod(x,1.055,-.67,.123,.18,j?0x14745e:0xb69829,12);
    rod(x,1.412,-.67,.055,.09,edge,12);
  }
  for(const s of [-1,1]) for (let j=0;j<3;j++) {
    const x=1.69*s, y=.98+j*.125, z=.73+.045*j, a=.08*j*s;
    box(x,y,z,.62,.12,.42,green,0,a);
    box(x,y,z+.021,.55,.076,.42,0xeee3aa,0,a);
  }
  box(-2.05,1.17,.75,.13,.55,.43,green,0,0,-.26);
  // Blue enamel globe with hand-drawn landmasses and a meridian hoop.
  const globe=new T.SphereGeometry(.32,high?56:24,high?40:16);
  const before=color.length;
  mesh(globe,-.91,1.24,-.62,0x56b6ec);
  const gp=globe.attributes.position;
  for(let j=0;j<gp.count;j++) {
    const x=gp.getX(j)*3, y=gp.getY(j)*3;
    if (sin(7*x+4*y)+cos(9*y-2*x)+sin(13*x-6*y)>.98) color[before+j]=0xd4ca87;
  }
  mesh(new T.TorusGeometry(.36,.017,high?12:4,high?64:24),-.91,1.24,-.62,gilt,0,1.1,.14);
  rod(-.91,.88,-.62,.14,.066,gilt);
  return [{xyz,uv,color,indices},...panels];
}
