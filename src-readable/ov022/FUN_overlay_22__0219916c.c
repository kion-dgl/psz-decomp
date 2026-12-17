// FUN_overlay_22__0219916c - readable. matched: src/ov022/FUN_overlay_22__0219916c.c
/* On the host, pick the next target player and broadcast the approach state from idle. */
#define OV_SELF_0219916C
#include "psz_ov022.h"

void BossMech_CoreDecideFromIdle(int *self)
{
    signed char payload[8];
    int value;
    if(BossMech_SubHostTimerReady(self)==1 && BossMech_CoreCheckPhaseEvent(self)!=1) {
        value=BossMech_FindLowestHpPlayer();
        BossMech_CoreCmdInit(payload);
        payload[0]=4;
        payload[1]=value;
        BossMech_ActorSendCoreCmd(OV_VPTR(self[1]),payload);
    }
}
