// FUN_overlay_22__0219d440 - readable. matched: src/ov022/FUN_overlay_22__0219d440.c
/* On the host, pick the lowest-HP player target and broadcast Chaos's attack state. */
#define OV_SELF_0219D440
#include "psz_ov022.h"

void BossMech_ChaosDecideFromIdle(int *self)
{
    signed char command[4];
    int target;
    if(BossMech_IsLocalHost()==1) {
        BossMech_ChaosCmdInit(command);
        target=BossMech_FindLowestHpPlayer();
        if(target!=-1) {
            command[0]=14;
            command[1]=target;
        } else
        {
            command[0]=10;
            command[1]=-1;
        }
        BossMech_ActorSendChaosCmd(OV_VPTR(self[1]),command);
    }
}
