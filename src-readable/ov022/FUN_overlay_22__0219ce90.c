// FUN_overlay_22__0219ce90 - readable. matched: src/ov022/FUN_overlay_22__0219ce90.c
/* Release and reset one Chaos ground hazard ring slot. */
#define OV_SELF_0219CE90
#include "psz_ov022.h"

void BossMech_ChaosClearRingSlot(char *p,int index)
{
    if(index>=0&&index<2) {
        int *record=(int *)(p+116+index*20);
        if(record[1]!=g_InvalidPropHandle)BossMech_SubReleaseEffect(p,record+1);
        BossMech_ChaosRingSlotInit(record);
    }
}
