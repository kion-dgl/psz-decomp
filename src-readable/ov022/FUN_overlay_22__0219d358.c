// FUN_overlay_22__0219d358 - readable. matched: src/ov022/FUN_overlay_22__0219d358.c
/* Reset Chaos attack counters and hide model and hitboxes while combined. */
#define OV_SELF_0219D358
#include "psz_ov022.h"

void BossMech_ChaosStateHideEnter(unsigned int *p)
{
    p[39]=0;
    p[40]=0;
    BossMech_SubSetVisible(p,0);
    BossMech_SubSetHitFlags(p,0);
}
