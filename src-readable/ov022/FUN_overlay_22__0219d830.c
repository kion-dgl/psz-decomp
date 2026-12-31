// FUN_overlay_22__0219d830 - readable. matched: src/ov022/FUN_overlay_22__0219d830.c
/* Enter Chaos's circular orbit barrage state with hit and guard flags enabled. */
#define OV_SELF_0219D830
#include "psz_ov022.h"

void BossMech_ChaosStateOrbitEnter(void *p)
{
    BossMech_SubSetVisible(p,1);
    BossMech_SubSetHitFlags(p,1);
    BossMech_SubSetGuardFlags(p,1);
}
