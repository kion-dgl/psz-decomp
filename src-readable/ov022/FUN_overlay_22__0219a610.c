// FUN_overlay_22__0219a610 - readable. matched: src/ov022/FUN_overlay_22__0219a610.c
/* Compute cosine-eased progress for this sub-actor's current state timer and duration. */
#define OV_SELF_0219A610
#include "psz_ov022.h"

int BossMech_SubGetStateEase(int *p)
{
    return BossMech_CosineEaseFx(BossMech_FxDivClamped(p[18],p[19]));
}
