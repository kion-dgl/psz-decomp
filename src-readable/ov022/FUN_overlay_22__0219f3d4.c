// FUN_overlay_22__0219f3d4 - readable. matched: src/ov022/FUN_overlay_22__0219f3d4.c
/* Deliver a received floor-grid element trap packet to the boss stage controller. */
#define OV_SELF_0219F3D4
#include "psz_ov022.h"

void BossMech_ActorRecvGridTrap(void **self,char *record)
{
    if(self[4]) BossMech_CtrlApplyGridTrap(self[4],record+12);
}
