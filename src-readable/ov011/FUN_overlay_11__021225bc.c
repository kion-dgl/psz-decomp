// FUN_overlay_11__021225bc - readable. matched: src/ov011/FUN_overlay_11__021225bc.c
/* Allocate and construct the top-screen class/race banner singleton if not yet created. */
#define OV_SELF_021225BC
#include "psz_ov011.h"

void CharCreate_BannerCreate(void)
{
    if (!g_CharCreate_BannerSlot) {
        void *banner = psz_new(28);
        if (banner)
            banner = CharCreate_BannerCtor(banner);
        g_CharCreate_BannerSlot = banner;
    }
}
