// FUN_overlay_7__0211e6cc - readable. matched: src/ov007/FUN_overlay_7__0211e6cc.c
/* Return the number of active entries stored in the global result-screen session. */
#define OV_SELF_0211E6CC
#include "psz_ov007.h"

int ResultScreen_GetEntryCount(void)
{
    return g_ResultScreen_Session[6];
}
