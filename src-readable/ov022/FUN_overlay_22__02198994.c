// FUN_overlay_22__02198994 - readable. matched: src/ov022/FUN_overlay_22__02198994.c
/* Pull root joint XZ into core position, clamp to arena bounds, and start an animation. */
#define OV_SELF_02198994
#include "psz_ov022.h"

void BossMech_CoreSyncRootAndAnim(unsigned char *self,int animation)
{
    BossMechVec3 position=*(BossMechVec3 *)(self+16);
    unsigned short angle=0;
    BossMech_SubGetJointPosYaw(self,0,&position,&angle);
    *(int *)(self+16)=position.x;
    *(int *)(self+24)=position.z;
    BossMech_SubClampInnerPos(self,(BossMechVec3 *)(self+16));
    BossMech_SubSetTransform(self,(BossMechVec3 *)(self+16),*OV_PTR(unsigned short *, (self+40)),*OV_PTR(unsigned short *, (self+42)),*OV_PTR(unsigned short *, (self+44)));
    BossMech_SubPlayAnim(self,animation);
}
