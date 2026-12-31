// FUN_overlay_22__0219a860 - readable. matched: src/ov022/FUN_overlay_22__0219a860.c
/* Return nonzero if the local player actor is currently in knockdown state 2. */
#define OV_SELF_0219A860
#include "psz_ov022.h"

int BossMech_IsLocalPlayerDown(void)
{
    signed char *p=g_LocalPlayerActor;
    return p && p[0x44]==2;
}
