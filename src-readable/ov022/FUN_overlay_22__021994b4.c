// FUN_overlay_22__021994b4 - readable. matched: src/ov022/FUN_overlay_22__021994b4.c
/* Enter the Humilias leap-slam state, syncing root position and leap animation. */
#define OV_SELF_021994B4
#include "psz_ov022.h"

void BossMech_CoreStateLeapEnter(unsigned int *p)
{
    p[19]=(OV_PTR(signed char *, p[2]))[66];
    BossMech_CoreSyncRootAndAnim(p,20);
    BossMech_SubSetVisible(p,1);
    BossMech_CoreSetPartHitMask(p,1,1);
}
