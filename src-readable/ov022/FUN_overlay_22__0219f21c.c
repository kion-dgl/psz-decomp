// FUN_overlay_22__0219f21c - readable. matched: src/ov022/FUN_overlay_22__0219f21c.c
/* Deliver a received Chaos state command packet to the boss stage controller. */
#define OV_SELF_0219F21C
#include "psz_ov022.h"

void BossMech_ActorRecvChaosCmd(void **self,char *record)
{
    if(self[4]) BossMech_CtrlApplyChaosPacket(self[4],record+12);
}
