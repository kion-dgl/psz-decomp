// FUN_overlay_11__021225a4 - readable. matched: src/ov011/FUN_overlay_11__021225a4.c
/* Return the top-screen class/race banner controller singleton pointer. */
#define OV_SELF_021225A4
#include "psz_ov011.h"

void *CharCreate_BannerGetInstance(void)
{
    return g_CharCreate_BannerSlot;
}
