// FUN_overlay_22__0219a408 - readable. matched: src/ov022/FUN_overlay_22__0219a408.c
/* Compute the signed shortest 16-bit angular delta from angle a to angle b. */
#define OV_SELF_0219A408
#include "psz_ov022.h"

int BossMech_AngleDelta(unsigned int a,unsigned int b)
{
    return (short)(b-a);
}
