// FUN_overlay_22__0219acc4 - readable. matched: src/ov022/FUN_overlay_22__0219acc4.c
/* Return nonzero on the local host once this sub-actor's state timer reaches its limit. */
#define OV_SELF_0219ACC4
#include "psz_ov022.h"

int BossMech_SubHostTimerReady(int *p)
{
    return BossMech_IsLocalHost()==1 && p[18]>=p[19];
}
