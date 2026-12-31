// FUN_overlay_22__0219c3f0 - readable. matched: src/ov022/FUN_overlay_22__0219c3f0.c
/* Enter Mobius's high-speed dive charge state with model visible and hitboxes off. */
#define OV_SELF_0219C3F0
#include "psz_ov022.h"

void BossMech_MobiusStateDiveEnter(void *p)
{
    BossMech_SubSetVisible(p,1);
    BossMech_SubSetHitFlags(p,0);
}
