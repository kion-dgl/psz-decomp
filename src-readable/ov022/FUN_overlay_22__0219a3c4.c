// FUN_overlay_22__0219a3c4 - readable. matched: src/ov022/FUN_overlay_22__0219a3c4.c
/* Advance a 16-bit angle toward a target angle by at most the given step size. */
#define OV_SELF_0219A3C4
#include "psz_ov022.h"

unsigned int BossMech_AngleStepToward(unsigned int current,unsigned int target,int step)
{
    int delta=(short)(target-current);
    if(delta>=(int)(0U-(unsigned int)step) && delta<=step)return target;
    if(delta<0)return (unsigned short)(current-(unsigned int)step);
    return (unsigned short)(current+(unsigned int)step);
}
