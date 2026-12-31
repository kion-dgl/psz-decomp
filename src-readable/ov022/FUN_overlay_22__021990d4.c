// FUN_overlay_22__021990d4 - readable. matched: src/ov022/FUN_overlay_22__021990d4.c
/* Wait for the combine animation to finish, then transition Humilias to idle. */
#define OV_SELF_021990D4
#include "psz_ov022.h"

void BossMech_CoreStateCombineUpdate(signed char *self)
{
    if(!self[0x136]) {
        self[0x136]=1;
        BossMech_CoreSetState(self,3,0);
    } else
    if(BossMech_SubIsAnimEnding(self))
        BossMech_CoreSetState(self,3,0);
}
