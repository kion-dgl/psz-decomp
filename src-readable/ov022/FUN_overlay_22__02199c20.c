// FUN_overlay_22__02199c20 - readable. matched: src/ov022/FUN_overlay_22__02199c20.c
/* Enter the Humilias spin-laser attack state (variant 10 or 11). */
#define OV_SELF_02199C20
#include "psz_ov022.h"

void BossMech_CoreStateSpinEnter(int *p)
{
    if(p[17]==10)BossMech_CoreSyncRootAndAnim(p,27);
    else BossMech_CoreSyncRootAndAnim(p,31);
    BossMech_SubSetVisible(p,1);
    BossMech_CoreSetPartHitMask(p,1,1);
}
