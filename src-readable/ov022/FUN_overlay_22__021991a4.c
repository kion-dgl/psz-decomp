// FUN_overlay_22__021991a4 - readable. matched: src/ov022/FUN_overlay_22__021991a4.c
/* Enter the Humilias turn-and-prepare state with part hitboxes enabled. */
#define OV_SELF_021991A4
#include "psz_ov022.h"

void BossMech_CoreStateTurnEnter(unsigned int *p)
{
    p[19]=(OV_PTR(signed char *, p[2]))[65];
    BossMech_SubPlayAnim(p,17);
    BossMech_SubSetVisible(p,1);
    BossMech_CoreSetPartHitMask(p,1,1);
}
