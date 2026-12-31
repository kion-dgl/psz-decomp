// FUN_overlay_21__0219c610 - readable. matched: src/ov021/FUN_overlay_21__0219c610.c
/* Step the tentacle whip attack orientation, hitbox, and completion check. */
#define OV_SELF_0219C610
#include "psz_ov021.h"

void BossOctoDiablo_TentState06WhipUpdate(void *self){
 void *owner=OV_VPTR_AT(self,4),*part=OV_VPTR_AT(self,8);
 switch(OV_S32_AT(self,0xc)){
 case 0: {
  BossOctoVec3 target,current,delta;
  if(BossOctoDiablo_TentacleQueryTargetPos(part,&target)){current=OV021_VEC_AT(part,0x60);G10_Vec3Sub(&delta,&target,&current);G8Vec3_NormalizeInPlace(&delta);AT1_FX_Atan2Idx(delta.x,delta.z);
   if(OV_U32_AT(self,0x34)>60||BossOctoDiablo_TentacleTrackTarget(part)){OV_S32_AT(self,0xc)=1;OV_S32_AT(self,0x34)=0;}
  }else{StageEvent_StartTrack(owner,OV_S32_AT(self,0x10),0x38,4096,0);OV_S32_AT(self,0xc)=2;OV_S32_AT(self,0x34)=0;}
 } break;
 case 1: {
  BossOctoVec3 target,current,delta;
  if(BossOctoDiablo_TentacleQueryTargetPos(part,&target)){
   unsigned short basis;
   current=OV021_VEC_AT(part,0x60);G10_Vec3Sub(&delta,&target,&current);G8Vec3_NormalizeInPlace(&delta);basis=(unsigned short)(OV_U16_AT(part,0x4c)+ BOSS_OCTO_ANGLE_HALF+OV_U16_AT(owner,0x108));
   basis=(unsigned short)(AT1_FX_Atan2Idx(delta.x,delta.z)-basis);if(BossOctoDiablo_TentacleStepYawToAngle(part,basis)||OV_U32_AT(self,0x34)>30){StageEvent_StartTrack(owner,OV_S32_AT(self,0x10),0x38,4096,0);OV_S32_AT(self,0xc)=2;OV_S32_AT(self,0x34)=0;}
  }else{StageEvent_StartTrack(owner,OV_S32_AT(self,0x10),0x38,4096,0);OV_S32_AT(self,0xc)=2;OV_S32_AT(self,0x34)=0;}
 } break;
 case 2:
  if(OV_S32_AT(self,0x34)==12||OV_S32_AT(self,0x34)==23){
   int index; int scale; BossOctoVec3 speed; short screen[2];
   if(OV_S32_AT(self,0x18)!=-1){ColliderPool_ReleaseSlot(owner,OV_S32_AT(self,0x18));OV_S32_AT(self,0x18)=-1;}
   index=(BossOctoDiablo_TentacleGetWorldYaw(part)>>4)*2;OV021_VEC_AT(self,0x1c)=OV021_VEC_AT(part,0x60);scale=g_BossOctoDiablo_FxParam_021a14c8;
   {int s=g_BossOctoDiablo_SinCosTable[index]; int c=g_BossOctoDiablo_SinCosTable[index+1];
   vec3_set(&speed,(int)(((long long)s*scale+2048)>>12),0,(int)(((long long)c*scale+2048)>>12));OV021_VEC_AT(self,0x28)=speed;}
   OV_S32_AT(self,0x18)=EffectPool_AllocSlot(owner,4,0,0);SubHud_CalcSpatialAudio(screen,SubHud_GetGlobalContext(),&OV021_VEC_AT(self,0x1c),0);StageAudio_PlayCue(0x1a,7,screen[0],screen[1],4);
  }else if(OV_S32_AT(self,0x34)==20&&OV_S32_AT(self,0x18)!=-1){ColliderPool_ReleaseSlot(owner,OV_S32_AT(self,0x18));OV_S32_AT(self,0x18)=-1;}
  if((OV_U32_AT(self,0x34)>=12&&OV_U32_AT(self,0x34)<20)||OV_U32_AT(self,0x34)>=23){OV_S32_AT(self,0x1c)+=OV_S32_AT(self,0x28);OV_S32_AT(self,0x20)+=OV_S32_AT(self,0x2c);OV_S32_AT(self,0x24)+=OV_S32_AT(self,0x30);ColliderPool_SetSlotPos(owner,OV_S32_AT(self,0x18),&OV021_VEC_AT(self,0x1c));}break;
 case 3:if(OV_U32_AT(self,0x34)>60&&BossOctoDiablo_TentacleStepYawToAngle(part,0)){OV_S32_AT(self,0xc)=4;OV_S32_AT(self,0x34)=0;}break;
 case 4:if(BossOctoDiablo_TentacleStepYawToCenter(part))OV_S32_AT(part,0x18)=2;break;
 }
 if(StageEvent_IsTrackEmpty(owner,OV_S32_AT(self,0x10))){if(OV_S32_AT(self,0x18)!=-1){ColliderPool_ReleaseSlot(owner,OV_S32_AT(self,0x18));OV_S32_AT(self,0x18)=-1;}StageEvent_StartTrack(owner,OV_S32_AT(self,0x10),0x2c,4096,0);OV_S32_AT(self,0xc)=3;OV_S32_AT(self,0x34)=0;}OV_S32_AT(self,0x34)++;
}
