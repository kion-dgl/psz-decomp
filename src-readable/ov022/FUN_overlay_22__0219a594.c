// FUN_overlay_22__0219a594 - readable. matched: src/ov022/FUN_overlay_22__0219a594.c
/* Compute (numerator << 12) / denominator clamped to the [0, 4096] fx32 range. */
#define OV_SELF_0219A594
#include "psz_ov022.h"

int BossMech_FxDivClamped(int numerator, int denominator) {
    if (denominator > 0) {
        int result = (numerator << 12) / denominator;
        if (result < 0) return 0;
        if (result > 4096) return 4096;
        return result;
    }
    return 0;
}
