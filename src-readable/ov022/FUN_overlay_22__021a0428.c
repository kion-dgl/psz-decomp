// FUN_overlay_22__021a0428 - readable. matched: src/ov022/FUN_overlay_22__021a0428.c
/* Return nonzero when the local console is the authoritative host for boss AI. */
#define OV_SELF_021A0428
#include "psz_ov022.h"

int BossMech_IsLocalHost(void)
{
    return BOSSMECH_CALL_THUMB_HOST(g_GameConfig_IsLocalHostThumb, g_GameLinkConfig);
}
