// FUN_overlay_22__0219c7e0 - readable. matched: src/ov022/FUN_overlay_22__0219c7e0.c
/* Simulate Mobius's defeat tumble under gravity and trigger ground impact explosion. */
#define OV_SELF_0219C7E0
#include "psz_ov022.h"

void BossMech_MobiusStateFallUpdate(int *self)
{
    if(self[5]>0) {
        (OV_PTR(unsigned short *, self))[20]+=(OV_PTR(unsigned short *, self))[55];
        G10_Vec3AddInPlace(self+4,self+7);
        self[8]-=82;
        BossMech_SubSetTransform(self,self+4,(OV_PTR(unsigned short *, self))[20],(OV_PTR(unsigned short *, self))[21],(OV_PTR(unsigned short *, self))[22]);
        if(self[18]%15==0) {
            int handle=BossMech_SubSpawnEffect(self,19,0,self+4);
            BossMech_SubSetEffectBit(self,handle,16,1);
        }
        if(self[5]<=0) {
            int handle;
            self[5]=0;
            BossMech_SubSetVisible(self,0);
            handle=BossMech_SubSpawnEffect(self,20,0,self+4);
            BossMech_SubSetEffectBit(self,handle,16,1);
            BossMech_PlaySpatialCue(self,3,3,self+4);
        }
    }
}
