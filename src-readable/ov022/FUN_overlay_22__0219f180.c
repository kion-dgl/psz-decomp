// FUN_overlay_22__0219f180 - readable. matched: src/ov022/FUN_overlay_22__0219f180.c
/* Deliver a received Mobius state command packet to the boss stage controller. */
#define OV_SELF_0219F180
#include "psz_ov022.h"

void BossMech_ActorRecvMobiusCmd(void **self,char *record)
{
    if(self[4]) BossMech_CtrlApplyMobiusPacket(self[4],record+12);
}
