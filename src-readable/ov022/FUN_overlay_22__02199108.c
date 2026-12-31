// FUN_overlay_22__02199108 - readable. matched: src/ov022/FUN_overlay_22__02199108.c
/* Enter the Humilias idle state, restoring visibility, hitboxes, and idle animation. */
#define OV_SELF_02199108
#include "psz_ov022.h"

void BossMech_CoreStateIdleEnter(int *p)
{
    p[19]=*(OV_PTR(signed char *, p[2])+64);
    BossMech_SubSetVisible(p,1);
    BossMech_CoreSetPartHitMask(p,1,1);
    if(BossMech_SubGetAnimId(p)==18)BossMech_SubPlayAnim(p,19);
    else BossMech_CoreSyncRootAndAnim(p,16);
}
