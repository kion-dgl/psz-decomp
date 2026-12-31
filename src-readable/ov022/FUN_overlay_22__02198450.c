// FUN_overlay_22__02198450 - readable. matched: src/ov022/FUN_overlay_22__02198450.c
/* Advance all 9 arena floor-grid hazard slots, spawning effects and hit checks. */
#define OV_SELF_02198450
#include "psz_ov022.h"

void BossMech_CoreUpdateGridSlots(void *self)
{
 int active=0,index,resource,kind,request,ok;BossMechGridSlot *slot;BossMechVec3 position;
 for(index=0;index<9;index++){
  slot=(BossMechGridSlot *)(OV_OFF_PTR(self, 0x5c))+index;
  if(slot->mode){
   if(slot->delay>0){
    if(slot->timer>=slot->delay){slot->timer=0;slot->delay=0;}
    else slot->timer++;
   }
   if(slot->delay==0){
    position.x=g_BossMech_GridCellCoords[index][0];position.y=0;position.z=g_BossMech_GridCellCoords[index][1];
    switch(slot->mode){
    case 0: break;
    case 1:case 3:
     switch(slot->timer){
     case 0:
      resource=21;
      if(slot->mode!=1&&slot->mode==3){
       switch(OV_S8_AT(self,0x135)){case 0:break;case 1:resource=21;break;case 2:resource=22;break;case 3:resource=23;break;case 4:resource=24;break;}
      }
      slot->handle=BossMech_SubSpawnEffect(self,resource,1,&position);
      BossMech_SubPlayCueAtPlayer(self,23);break;
     case 90:
      if(!(g_BossMech_CoreInitFlags[0] & 1)){g_BossMech_CoreGridScaleVec.x=4096;g_BossMech_CoreGridScaleVec.y=61;g_BossMech_CoreGridScaleVec.z=4096;g_BossMech_CoreInitFlags[0] |= 1;}
      resource=BossMech_SubSpawnEffect(self,25,0,&position);
      BossMech_SubSetEffectScale(self,resource,&g_BossMech_CoreStaticData);break;
     case 150:
      BossMech_SubReleaseEffect(self,&slot->handle);BossMech_GridSlotInit(slot);break;
     }
     if(slot->timer>=90&&slot->timer>=105){
      kind=15;
      if(slot->mode!=1&&slot->mode==3){
       switch(OV_S8_AT(self,0x135)){case 0:break;case 1:kind=16;break;case 2:kind=17;break;case 3:kind=18;break;case 4:kind=19;break;}
      }
      BossMech_CoreHitPlayersInCell(self,index,kind);
     }
     if(slot->mode)slot->timer++;
     break;
    case 2:
     switch(slot->timer){
     case 0:
      resource=21;
      switch(OV_S8_AT(self,0x135)){case 0:break;case 1:resource=21;break;case 2:resource=22;break;case 3:resource=23;break;case 4:resource=24;break;}
      resource=BossMech_SubSpawnEffect(self,resource,1,&position);slot->handle=resource;
      BossMech_SubFadeOutEffect(self,resource);BossMech_SubPlayCueAt(self,21,&position);slot->timer=1;
      break;
     case 1: break;
     }
     break;
    }
   }
  }
  if(((slot->mode&&slot->delay==0)?BOSSMECH_E1:BOSSMECH_E0)==1)active=1;
 }
 ok=0;
 if(OV_S32_AT(self,0x44)&&OV_S32_AT(self,0x44)!=1&&OV_S32_AT(self,0x44)!=2)ok=1;
 if(ok==1){
  request=-1;
  if(active==1){if(OV_S32_AT(self,0x144)!=5)request=5;}
  else if(OV_S32_AT(self,0x144)!=4)request=4;
  if(request!=-1){OV_S32_AT(self,0x144)=request;BossMech_SetArenaCameraMode(OV_S32_AT(self,0x144));}
 }
}
