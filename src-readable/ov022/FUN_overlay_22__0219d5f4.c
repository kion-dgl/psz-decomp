// FUN_overlay_22__0219d5f4 - readable. matched: src/ov022/FUN_overlay_22__0219d5f4.c
/* Enter Chaos's combine preparation state with hit and guard flags active. */
#define OV_SELF_0219D5F4
#include "psz_ov022.h"

void BossMech_ChaosStateCombinePrepEnter(unsigned char *p)
{
    *(int *)(p+188)=0;
    *(int *)(p+192)=0;
    *(int *)(p+76)=45;
    BossMech_SubSetVisible(p,1);
    BossMech_SubSetHitFlags(p,1);
    BossMech_SubSetGuardFlags(p,1);
}
