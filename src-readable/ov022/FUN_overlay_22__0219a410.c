// FUN_overlay_22__0219a410 - readable. matched: src/ov022/FUN_overlay_22__0219a410.c
/* Compute the unsigned shortest 16-bit angular distance between two angles. */
#define OV_SELF_0219A410
#include "psz_ov022.h"

int BossMech_AngleAbsDelta(unsigned int a,unsigned int b)
{
    int difference=(short)(b-a);
    if(difference<0) difference=-difference;
    return difference;
}
