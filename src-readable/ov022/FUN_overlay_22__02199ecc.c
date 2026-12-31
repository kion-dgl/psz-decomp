// FUN_overlay_22__02199ecc - readable. matched: src/ov022/FUN_overlay_22__02199ecc.c
/* Enter the Humilias split-separation state, playing warning audio and animation. */
#define OV_SELF_02199ECC
#include "psz_ov022.h"

void BossMech_CoreStateSplitEnter(signed char *p)
{
    if(p[311]<2)p[311]++;
    BossMech_SubPlayCueSelf(p,19);
    BossMech_SubPlayAnim(p,39);
    BossMech_SubSetVisible(p,1);
    BossMech_CoreSetPartHitMask(p,1,1);
}
