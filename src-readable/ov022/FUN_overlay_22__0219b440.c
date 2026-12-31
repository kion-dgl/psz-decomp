// FUN_overlay_22__0219b440 - readable. matched: src/ov022/FUN_overlay_22__0219b440.c
/* Maintain the combine-charge energy effect when Chaos enters its combine states. */
#define OV_SELF_0219B440
#include "psz_ov022.h"

void BossMech_MobiusUpdateLinkFx(int *self)
{
    int active=0;
    void *other=OV_VPTR(((int *)self[2])[14]);
    if(other && BossMech_ChaosIsCombining(other)==1)active=1;
    if(active==1) {
        BossMechVec3 position=*(BossMechVec3 *)(self+4);
        unsigned short angle=0;
        BossMech_SubGetJointPosYaw(self,12,&position,&angle);
        if(self[24]==g_InvalidPropHandle) {
            self[24]=BossMech_SubSpawnEffect(self,11,1,&position);
            BossMech_SubSetEffectBit(self,self[24],16,1);
        } else
        BossMech_SubSetEffectPos(self,self[24],&position);
    } else
    BossMech_SubReleaseEffect(self,self+24);
}
