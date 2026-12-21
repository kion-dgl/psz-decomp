// FUN_overlay_11__021225e0 - readable. matched: src/ov011/FUN_overlay_11__021225e0.c
/* Virtually destroy the top-screen class/race banner singleton and clear its global pointer. */
#define OV_SELF_021225E0
#include "psz_ov011.h"

void CharCreate_BannerDestroy(void)
{
    void *banner = g_CharCreate_BannerSlot;
    if (banner) {
        if (banner) {
            if (banner)
                OV011_VCALL_SLOT(banner, 2);
            g_CharCreate_BannerSlot = 0;
        }
    }
}
