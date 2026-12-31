// FUN_overlay_22__0219f2c4 - readable. matched: src/ov022/FUN_overlay_22__0219f2c4.c
/* Deliver a received Humilias core state command packet to the stage controller. */
#define OV_SELF_0219F2C4
#include "psz_ov022.h"

void BossMech_ActorRecvCoreCmd(void **self,char *record)
{
    if(self[4]) BossMech_CtrlApplyCorePacket(self[4],record+12);
}
