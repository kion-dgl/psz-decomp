// ov017 allocates six consecutive backgrounds per field. Within each set
// they follow the route through ov004, regardless of chapter or race.
// Coordinates are player X,Z at the room's entrance, measured in the
// quest runs before the first movement input. Yaw points back at the eye.
const names=['valley','wetlands','snowfield','makara','paru','arca','shrine'];
const rooms=['a_sa1','a_ga1','e_ia1','b_sa1','b_ga1','z_na1'];
const starts=[
  [[-1.80273,1.58887],[-6,22],[3.173,16.282,.035],[-5.115,-15.445],[5,22],[.338,13.753]],
  [[0,3.446],[0,20],[-10.65,12.793],[-.804,-17.099],[-8,22],[.146,12.532]],
  [[.167,8.127],[-.5,22],[6.258,15.391],[.167,-23.083],[-3,22],[-1.139,6.382]],
  [[.006,10.794,-3.117],[0,22],[.22,12.442],[.012,-16.308],[0,22],[.079,-15.587,Math.PI]],
  [[.027,-1.004],[0,22],[.103,12.044],[1.492,-9.338],[-3,22],[.02,10.572]],
  [[.146,-3.912],[0,22],[17.047,6.289],[.011,-11.11],[.019,17.587],[.011,8.094]],
  [[-.167,16.127],[0,22],[-16.283,17.179,-.797],[.049,-9.838],[0,22],[.033,5.938]],
];

// Some side quests enter the same geometry from a different point or
// direction. Reclip the stage for those cameras when generating the pack.
const variants=[
  [10,[5],3.02,13.95], [13,[5],.34,16.05],
  [14,[4],0,2.604], [16,[4],-10.65,11.58], [16,[12],-10.65,11.81],
  [19,[4],.1,13.88], [19,[12],-.13,13.4],
  [22,[10],6.26,12.16], [25,[2,10],-1.2,9.63],
  [26,[7],0,5.5,Math.PI], [28,[7,13],-.01,15.19], [29,[13],0,-14.08],
  [31,[7,13],.03,12.57,0],
  [32,[6],.03,-1.85], [34,[6],.31,14.6], [35,[1],1.47,-10.05], [37,[6],.1,10.93],
  [40,[8,14],16.98,16.05], [41,[8],.14,-19.68], [42,[14],0,12.85],
  [44,[9],0,13.04], [46,[9],-18.53,19.37], [47,[9],0,-16.34],
  [47,[15],.08,-10.98], [50,[9,15],.05,10.06],
];

function stage(bg,quests,x,z,yaw) {
  const area=Math.floor((bg-8)/6);
  const room=bg===50?'s07z_na2':bg===55?'s087_na1':'s0'+(area+1)+rooms[(bg-8)%6];
  const folder=(bg===55?'tower':names[room[2]-1])+'_'+room[3];
  const sideMask=quests.reduce((mask,n)=>mask|(1<<n),0);
  return {bg,sideMask,path:folder+'/'+room+'/lndmd/'+room+'_m',x,z,
          yaw:yaw??(room.endsWith('_sa1')?Math.PI:0)};
}

// b50 is the second Shrine arena. The Tower completion script has no
// numbered field backdrop, so reserve slot 55 for its summit.
export const fields=starts.flat().map((start,i)=>stage(8+i,[],...start));
fields.push(stage(50,[],.053,9.109),stage(55,[],0,15.75));
for (const [bg,quests,x,z,yaw] of variants)
  fields.push(stage(bg,quests,x,z,yaw??fields[bg-8].yaw));
fields.push({bg:51,sideMask:0},{bg:52,sideMask:0});
