// FUN_overlay_22__0219c910 - readable. matched: src/ov022/FUN_overlay_22__0219c910.c
/* Zero a 4-byte player cooldown or flag array on the Chaos sub-actor. */
#define OV_SELF_0219C910
#include "psz_ov022.h"

void BossMech_ChaosZero4(char *p)
{
    *(char *)(p + 0) = 0;
    *(char *)(p + 1) = 0;
    *(char *)(p + 2) = 0;
    *(char *)(p + 3) = 0;
}
