// FUN_overlay_22__0219e6b0 - readable. matched: src/ov022/FUN_overlay_22__0219e6b0.c
/* Aim and execute Chaos's tracked beam-lunge attack with synchronized audio. */
#define OV_SELF_0219E6B0
#include "psz_ov022.h"

void BossMech_ChaosStateBeamUpdate(void *self){
 int start=OV_S32_AT(self,0xc8),end=!start?75:start+29;void *target;int trigger,x,z,distance,ratio,amount;unsigned short angle;
 if(!start&&OV_S32_AT(self,0x48)<=44){
  target=BossMech_FindActivePlayer(OV_S8_AT(self, 0x5b),1);
  if(target){angle=AT1_FX_Atan2Idx(OV_S32_AT(target,0xb4)-OV_S32_AT(self,0x10),OV_S32_AT(target,0xbc)-OV_S32_AT(self,0x18));ratio=(-OV_S32_AT(self,0x48))/-44;amount=(0x3334*ratio)/4096+ 3276;OV_U16_AT(self,0x2a)=BossMech_AngleStepToward(OV_U16_AT(self,0x2a),angle,(unsigned short)amount);}
  OV_S32_AT(self,0x1c)=(int)(((long long)g_SinCosTable[(OV_U16_AT(self,0x2a)>>4)*2]*0x16b8+ 2048)>>12);
  OV_S32_AT(self,0x24)=(int)(((long long)g_SinCosTable[(OV_U16_AT(self,0x2a)>>4)*2+1]*0x16b8+ 2048)>>12);
  OV_S32_AT(self,0x10)+=OV_S32_AT(self,0x1c);OV_S32_AT(self,0x18)+=OV_S32_AT(self,0x24);
  OV_S32_AT(self,0x14)+=(int)(((long long)(-2048-OV_S32_AT(self,0x14))*2048+2048)>>12);
  trigger=0;
  if(OV_S32_AT(self,0x48)==44)trigger=1;
  else if(target){x=OV_S32_AT(target,0xb4)-OV_S32_AT(self,0x10);z=OV_S32_AT(target,0xbc)-OV_S32_AT(self,0x18);
   distance=(int)(((long long)x*x+2048)>>12)+(int)(((long long)z*z+2048)>>12);
   if(distance<=0x19000){angle=AT1_FX_Atan2Idx(x,z);if(BossMech_AngleAbsDelta(OV_U16_AT(self,0x2a),angle)<=4096)trigger=1;}
  }
  if(trigger==1){BossMech_SubPlayCueSelf(self,4);OV_S32_AT(self,0xc8)=OV_S32_AT(self,0x48)+1;}
 }else if(start>0&&OV_S32_AT(self,0x48)>=start&&OV_S32_AT(self,0x48)<=end){
  OV_U16_AT(self,0x28)-=0x888;amount=(0x2800*(OV_S32_AT(self,0x48)-OV_S32_AT(self,0xc8)))/30;
  OV_S32_AT(self,0x14)=amount+((int)(((long long)g_SinCosTable[(((int)((unsigned int)OV_U16_AT(self,0x28)>>1))>>4)*2]*0x3800+2048)>>12)-2048);
  OV_S32_AT(self,0x10)+=OV_S32_AT(self,0x1c);OV_S32_AT(self,0x18)+=OV_S32_AT(self,0x24);
 }
 BossMech_SubClampArenaPos(self,OV_OFF_PTR(self, 0x10));BossMech_SubSetTransform(self,OV_OFF_PTR(self, 0x10),OV_U16_AT(self,0x28),OV_U16_AT(self,0x2a),OV_U16_AT(self,0x2c));
 if(OV_S32_AT(self,0xc8)>0&&OV_S32_AT(self,0x48)==OV_S32_AT(self,0xc8))BossMech_SubAllocCollider(self,5,0);
 else if(OV_S32_AT(self,0x48)==end)BossMech_SubReleaseCollider(self);
 if(BossMech_SubHasCollider(self)==1)BossMech_SubSetColliderXZ(self,OV_S32_AT(self,0x10),OV_S32_AT(self,0x18));
 BossMech_SubPlaySfxAt(self,2,OV_OFF_PTR(self, 0x10));
 if(BossMech_SubGetBossKind(self)==0x41)BossMech_ChaosSetBoosterFx(self,1);
 if(OV_S32_AT(self,0x48)>=74)BossMech_ChaosSetState(self,10,0);
}
