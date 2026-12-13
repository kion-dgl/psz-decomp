// FUN_overlay_22__0219936c - readable. matched: src/ov022/FUN_overlay_22__0219936c.c
/* Interpolate Humilias forward lunge trajectory across the arena and decide follow-up. */
#define OV_SELF_0219936C
#include "psz_ov022.h"

void BossMech_CoreStateDashUpdate(char *self)
{
    int threshold;
    int weight=BossMech_SubGetStateEase(self),value,x,z;
    unsigned zBits,xBits;
    BossMechVec3 target;
    value=*OV_PTR(signed char *, (self+ 335));
    if(value>0)zBits=SoftFloat_Mul(0x3f000000,SoftFloat_FromInt((int)((unsigned)value<<12)));
    else zBits=SoftFloat_Div(SoftFloat_FromInt((int)((unsigned)value<<12)),0x3f000000);
    value=*OV_PTR(signed char *, (self+ 334));
    if(value>0)xBits=SoftFloat_Mul(0x3f000000,SoftFloat_FromInt((int)((unsigned)value<<12)));
    else xBits=SoftFloat_Div(SoftFloat_FromInt((int)((unsigned)value<<12)),0x3f000000);
    x=SoftFloat_ToInt(xBits);
    z=SoftFloat_ToInt(zBits);
    vec3_set(&target,x,*(int *)(self+ 20),z);
    BossMech_Vec3LerpFx(self+ 16,self+ 48,&target,weight);
    *OV_PTR(unsigned short *, (self+ 42))=BossMech_CoreStepYawToPlayer(self,*OV_PTR(signed char *, (self+ 333)));
    BossMech_SubSetTransform(self,self+ 16,*OV_PTR(unsigned short *, (self+ 40)),*OV_PTR(unsigned short *, (self+ 42)),*OV_PTR(unsigned short *, (self+ 44)));
    BossMech_CoreSpawnStepRipple(self,FieldRand_Mod(1229)+2867);
    threshold=(unsigned)*(int *)(self+ 76)-15;
    if(BossMech_SubGetAnimId(self)==18&&*(int *)(self+ 72)>=threshold)BossMech_SubPlayAnim(self,19);
    if(*(int *)(self+ 72)<=threshold)BossMech_SubPlaySfxSelf(self,11);
    BossMech_CoreDecideAfterDash(self);
}
