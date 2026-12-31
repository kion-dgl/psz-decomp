// FUN_overlay_22__021995b8 - readable. matched: src/ov022/FUN_overlay_22__021995b8.c
/* Enter the Humilias left-arm sweep attack state. */
#define OV_SELF_021995B8
#include "psz_ov022.h"

void BossMech_CoreStateSweepLEnter(void *p)
{
    BossMech_SubPlayAnim(p,21);
    BossMech_SubSetVisible(p,1);
    BossMech_CoreSetPartHitMask(p,1,1);
}
