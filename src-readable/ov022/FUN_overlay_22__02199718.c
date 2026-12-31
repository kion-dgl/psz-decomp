// FUN_overlay_22__02199718 - readable. matched: src/ov022/FUN_overlay_22__02199718.c
/* Enter the Humilias right-arm sweep attack state. */
#define OV_SELF_02199718
#include "psz_ov022.h"

void BossMech_CoreStateSweepREnter(void *p)
{
    BossMech_SubPlayAnim(p,24);
    BossMech_SubSetVisible(p,1);
    BossMech_CoreSetPartHitMask(p,1,1);
}
