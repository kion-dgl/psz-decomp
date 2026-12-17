// FUN_overlay_22__021994e0 - readable. matched: src/ov022/FUN_overlay_22__021994e0.c
/* Advance the Humilias leap arc toward the target tile and transition on landing. */
#define OV_SELF_021994E0
#include "psz_ov022.h"

void BossMech_CoreStateLeapUpdate(char *self)
{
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
    BossMech_SubSetTransform(self,self+ 16,*OV_PTR(unsigned short *, (self+ 40)),*OV_PTR(unsigned short *, (self+ 42)),*OV_PTR(unsigned short *, (self+ 44)));
    if(BossMech_SubIsAnimEnding(self))BossMech_SubPlayAnim(self,16);
    if(*(int *)(self+ 72)==10)BossMech_SubPlayCueSelf(self,12);
    if(*(int *)(self+ 72)>=*(int *)(self+ 76))BossMech_CoreSetState(self,3,0);
}
