// FUN_overlay_11__021225b0 - readable. matched: src/ov011/FUN_overlay_11__021225b0.c
/* Return the top-screen class/race banner controller singleton pointer (alternate entry). */
#define OV_SELF_021225B0
#include "psz_ov011.h"

void *CharCreate_BannerGetInstanceAlt(void)
{
    return g_CharCreate_BannerSlot;
}
