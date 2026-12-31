// FUN_overlay_22__0219946c - readable. matched: src/ov022/FUN_overlay_22__0219946c.c
/* On the host, chain a follow-up attack after a dash or return to idle. */
#define OV_SELF_0219946C
#include "psz_ov022.h"

void BossMech_CoreDecideAfterDash(int *self)
{
    signed char command[8];
    if(BossMech_SubHostTimerReady(self)==1) {
        if(!BossMech_FindActivePlayer((OV_PTR(signed char *, self))[0x14d],0) || BossMech_CoreSelectFollowup(self)!=1) {
            BossMech_CoreCmdInit(command);
            command[0]=3;
            command[1]=-1;
            BossMech_ActorSendCoreCmd(OV_VPTR(self[1]),command);
        }
    }
}
