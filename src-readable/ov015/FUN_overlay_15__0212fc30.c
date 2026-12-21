// FUN_overlay_15__0212fc30 - readable. matched: src/ov015/FUN_overlay_15__0212fc30.c
/* Initialize connection-detail menu cursor, assets, banner, and highlight box. */
#define OV_SELF_0212FC30
#include "psz_ov015_b.h"

void WifiPlayB_EnterDetailMenuScene(void)
{
    unsigned char *cfg = WifiPlayB_GetActiveProfile();

    g_WifiPlayB_DetailMenuCtx.c = 0;
    if (g_WifiPlayB_DetailMenuCtx.a == 0)
        g_WifiPlayB_DetailMenuCtx.a = 1;
    if (WifiPlayB_GetUtilityRegion()) {
        if (g_WifiPlayB_DetailMenuCtx.b == 2)
            g_WifiPlayB_DetailMenuCtx.b = 0;
        if (g_WifiPlayB_DetailMenuCtx.a == 2)
            g_WifiPlayB_DetailMenuCtx.a = 1;
    }
    WifiPlayB_LoadDetailMenuBg();
    WifiPlayB_ClearTopTitle();
    WifiPlayB_DrawHeaderBanner(0x32, g_WifiPlayB_DetailBannerIds[WifiPlayB_GetUtilityRegion()], cfg[0xf4] + 1);
    WifiPlayB_SetFooterGuide(1);
    WifiPlayB_SetHighlightBox(
        g_WifiPlayB_DetailBoxLeft[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0],
        g_WifiPlayB_DetailBoxRight[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0],
        g_WifiPlayB_DetailBoxTop[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0],
        g_WifiPlayB_DetailBoxBottom[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0]);
    WifiPlayB_SetNextSceneProc(WifiPlayB_DetailMenuLoopProc);
}
