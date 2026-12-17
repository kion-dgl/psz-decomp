// FUN_overlay_22__0219f34c - readable. matched: src/ov022/FUN_overlay_22__0219f34c.c
/* Deliver a received floor-grid wave packet to the boss stage controller. */
#define OV_SELF_0219F34C
#include "psz_ov022.h"

void BossMech_ActorRecvGridWave(void **self,char *record)
{
    if(self[4]) BossMech_CtrlApplyGridWave(self[4],record+12);
}
