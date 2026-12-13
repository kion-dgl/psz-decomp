// FUN_overlay_0__0211ed60 - readable. matched: src/ov000/FUN_overlay_0__0211ed60.c
/* Multiply two 20.12 fixed-point signed values with half-bit rounding. */
#include "psz_ov_boot.h"

unsigned int TitleSeq_FxMul(int lhs, int rhs)
{
    return OV_UINT((OV_S64(lhs) * rhs + 2048) >> 12);
}
