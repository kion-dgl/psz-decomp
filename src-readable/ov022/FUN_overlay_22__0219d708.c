// FUN_overlay_22__0219d708 - readable. matched: src/ov022/FUN_overlay_22__0219d708.c
/* Enter Chaos's combine hold state with model, hit, and guard flags enabled. */
#define OV_SELF_0219D708
#include "psz_ov022.h"

void BossMech_ChaosStateCombineHoldEnter(void *p)
{
    BossMech_SubSetVisible(p,1);
    BossMech_SubSetHitFlags(p,1);
    BossMech_SubSetGuardFlags(p,1);
}
