// FUN_overlay_22__0219c91c - readable. matched: src/ov022/FUN_overlay_22__0219c91c.c
/* Reset one Chaos hazard ring slot's timer, effect handle, and world position. */
#define OV_SELF_0219C91C
#include "psz_ov022.h"

void BossMech_ChaosRingSlotInit(unsigned int *p)
{
    p[0]=0;
    p[1]=g_InvalidPropHandle;
    *(BossMechVec3 *)(p+2)=g_ZeroVec3Const;
}
