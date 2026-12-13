// FUN_overlay_22__0219c1d8 - readable. matched: src/ov022/FUN_overlay_22__0219c1d8.c
/* Execute Mobius's airborne bounce, bolt volleys, and landing shockwave attack. */
#define OV_SELF_0219C1D8
#define OV022_ARM_MATH_CALLS
#include "psz_ov022.h"

void BossMech_MobiusStateBounceUpdate(void *self)
{
 int frame,count,spacing,at,i,half;BossMechVec3 direction;
 if(!(g_BossMech_MobiusInitFlags[6]&1)){g_BossMech_MobiusStaticData[4]=0xd55;g_BossMech_MobiusInitFlags[6]|=1;}
 frame=OV_S32_AT(self,0x48);
 if(frame<=6){int turn=BossMech_AngleDelta(OV_U16_AT(self,0x28),0xf400);OV_U16_AT(self,0x28)+=turn/2;}
 else if(frame>=7&&frame<=24){
  {int z=OV_S8_AT(self,0x5d)*4096;direction.x=OV_S8_AT(self,0x5c)*4096;direction.y=0x1800;direction.z=z;}
  Vec3U32_SubAssign(&direction,BOSSMECH_VEC3_PTR(self,0x10));
  if((VecFx32_LengthV5(&direction)>g_BossMech_MobiusStaticData[4])?BOSSMECH_E1:BOSSMECH_E0){
   G8Vec3_NormalizeInPlace(&direction);G8Vec3_ScaleByFx(&direction,&g_BossMech_MobiusBounceTurn);
  }else{half=0x800;G8Vec3_ScaleByFx(&direction,&half);}
  G10_Vec3AddInPlace(BOSSMECH_VEC3_PTR(self,0x10),&direction);
 }else if(frame>=25&&frame<=54){
  int turn;
  BossMech_SubTurnLerpToPlayer(self,OV_S8_AT(self,0x5b),0x333);
  turn=BossMech_AngleDelta(OV_U16_AT(self,0x28),0);OV_U16_AT(self,0x28)+=turn/2;
  OV_S32_AT(self,0x20)-=0x21;G10_Vec3AddInPlace(BOSSMECH_VEC3_PTR(self,0x10),BOSSMECH_VEC3_PTR(self,0x1c));
  if(OV_S32_AT(self,0x14)<0){
   if(BossMech_SubIsInsideInnerArena(self,OV_S32_AT(self,0x10),OV_S32_AT(self,0x18))==1){
    OV_S32_AT(self,0x14)=0;
    if(OV_S32_AT(self,0x20)<0)OV_S32_AT(self,0x20)=(int)(((long long)OV_S32_AT(self,0x20)*-0xc00+ 2048)>>12);
   }else OV_S32_AT(self,0x20)+=0x44;
  }
  count=OV_S8_AT(OV_VPTR_AT(OV_VPTR_AT(self,8),0x3c),6);
  if(count>=1&&OV_S32_AT(self,0x48)>=18&&OV_S32_AT(self,0x48)<=54){
   at=54;spacing=(at-90)/count;
   for(i=0;i<count;i++){
    if(OV_S32_AT(self,0x48)==at){BossMech_SubEmitBoltFromJoint(self,3,8);BossMech_SubEmitBoltFromJoint(self,4,8);}
    at+=spacing;
   }
  }
 }
 BossMech_SubClampArenaPos(self,BOSSMECH_VEC3_PTR(self,0x10));
 BossMech_SubSetTransform(self,BOSSMECH_VEC3_PTR(self,0x10),OV_U16_AT(self,0x28),OV_U16_AT(self,0x2a),OV_U16_AT(self,0x2c));
 if(OV_S32_AT(self,0x48)==7)BossMech_SubAllocCollider(self,7,0);
 else if(OV_S32_AT(self,0x48)==24)BossMech_SubReleaseCollider(self);
 if(BossMech_SubHasCollider(self)==1)BossMech_SubSetColliderXZ(self,OV_S32_AT(self,0x10),OV_S32_AT(self,0x18));
 BossMech_SubPlaySfxSelf(self,0);
 if(OV_S32_AT(self,0x48)%6==0)BossMech_SubSpawnEffect(self,0,0,BOSSMECH_VEC3_PTR(self,0x10));
 if(BossMech_SubGetBossKind(self)==0x41)BossMech_MobiusSetBoosterFx(self,1);
 if(OV_S32_AT(self,0x48)>=54)BossMech_MobiusSetState(self,9,0);
}
