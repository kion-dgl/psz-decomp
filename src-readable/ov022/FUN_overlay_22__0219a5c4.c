// FUN_overlay_22__0219a5c4 - readable. matched: src/ov022/FUN_overlay_22__0219a5c4.c
/* Compute a cosine-eased fx32 progress value from numerator/denominator. */
#define OV_SELF_0219A5C4
#include "psz_ov022.h"

int BossMech_SmoothStepRatio(int value,int total)
{
    return BossMech_CosineEaseFx(BossMech_FxDivClamped(value,total));
}
