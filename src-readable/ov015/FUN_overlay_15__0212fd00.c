// FUN_overlay_15__0212fd00 - readable. matched: src/ov015/FUN_overlay_15__0212fd00.c
/* Load connection-detail BG assets and palette resource, then set BG priorities. */
#define OV_SELF_0212FD00
#include "psz_ov015_b.h"

unsigned int WifiPlayB_LoadDetailMenuBg(void)
{
    struct WifiPlayB_0212FD00_Pal22 pal = *(const struct WifiPlayB_0212FD00_Pal22 *)OV_U32(g_WifiPlayB_DetailPalName);
    OvVu16 *sub = OV015B_REG_SUB_BG0CNT_PTR;
    OvVu16 *main = OV015B_REG_MAIN_BG1CNT_PTR;
    unsigned int val;

    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_DetailBgCharPath), OV_PTR(WifiPlayB_0212FD00_Copy, OV_U32(GX_LoadBG2Char)));
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_DetailBgPalPath), OV_PTR(WifiPlayB_0212FD00_Copy, OV_U32(GX_LoadBGPltt)));
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_DetailBgScrPath), OV_PTR(WifiPlayB_0212FD00_Copy, OV_U32(GX_LoadBG2Scr)));
    g_WifiPlayB_DetailMenuCtx.owner = WifiPlayB_LoadAssetFile(WifiPlayB_FormatAssetPath(&pal), 0, 4);
    sub[0] = (sub[0] & ~3) | 3;
    sub[1] = (sub[1] & ~3) | 3;
    main[0] = (main[0] & ~3) | 3;
    val = (main[1] & ~3) | 3;
    main[1] = val;
    return val;
}
