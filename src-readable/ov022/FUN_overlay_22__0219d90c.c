// FUN_overlay_22__0219d90c - readable. matched: src/ov022/FUN_overlay_22__0219d90c.c
/* Enter Chaos's hover reposition state and record initial elevation band. */
#define OV_SELF_0219D90C
#include "psz_ov022.h"

void BossMech_ChaosStateHoverEnter(int *self)
{
    self[42]=0;
    if(self[5]>=0x1e66 && self[5]<=0x219a)self[42]=1;
    self[19]=(OV_PTR(signed char *, self[2]))[0x44];
    OV_S16_AT(self, 0x28)=0;
    OV_S16_AT(self, 0x2c)=0;
    BossMech_SubSetVisible(self,1);
    BossMech_SubSetHitFlags(self,1);
    BossMech_SubSetGuardFlags(self,1);
    BossMech_SubPlayAnim(self,4);
}
