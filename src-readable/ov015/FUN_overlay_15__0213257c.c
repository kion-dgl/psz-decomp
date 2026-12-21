// FUN_overlay_15__0213257c - readable. matched: src/ov015/FUN_overlay_15__0213257c.c
/* Update even banner sprite graphics/palettes for the given mode and reload BG. */
#define OV_SELF_0213257C
#include "psz_ov015_b.h"

void WifiPlayB_SwapBannerSprites(unsigned int mode) {
    int i;
    for (i = 0; i < 5; i += 2) {
        void *slot = WifiPlayB_GetSpriteOamEntry(g_WifiPlayB_BannerCtx.sprites[i], 0);
        WifiPlayB_CopyCellToOam(1, g_WifiPlayB_BannerCellIds[mode][i], slot);
        WifiPlayB_SetSpritePriority(g_WifiPlayB_BannerCtx.sprites[i], -1, 0);
        WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, g_WifiPlayB_BannerSpritePos[i].x, g_WifiPlayB_BannerSpritePos[i].y);
        WifiPlayB_SetSpriteBlendAndPal(g_WifiPlayB_BannerCtx.sprites[i], -1, 0, g_WifiPlayB_BannerPalIds[mode][i]);
    }
    WifiPlayB_LoadBannerBgScr(mode);
}
