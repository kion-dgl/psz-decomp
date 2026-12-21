// FUN_overlay_22__0219dd1c - readable. matched: src/ov022/FUN_overlay_22__0219dd1c.c
/* Enter Chaos's curved aerial sweep-charge state with attack animation 4. */
#define OV_SELF_0219DD1C
#include "psz_ov022.h"

void BossMech_ChaosStateSweepEnter(int *p)
{
    p[47]++;
    *(BossMechVec3 *)(p+7)=g_ZeroVec3Const;
    BossMech_SubSetVisible(p,1);
    BossMech_SubSetHitFlags(p,0);
    BossMech_SubPlayAnim(p,4);
}
