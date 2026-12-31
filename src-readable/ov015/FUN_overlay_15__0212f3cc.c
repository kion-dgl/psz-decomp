// FUN_overlay_15__0212f3cc - readable. matched: src/ov015/FUN_overlay_15__0212f3cc.c
/* Load slot-select OBJ/BG assets, enable OBJ plane, and set BG priorities. */
#define OV_SELF_0212F3CC
#include "psz_ov015_b.h"

unsigned int WifiPlayB_LoadSlotSelectBg(void)
{
    struct WifiPlayB_0212F3CC_Pal22 pal = *(const struct WifiPlayB_0212F3CC_Pal22 *)OV_U32(g_WifiPlayB_SlotSelectPalName);
    OvVu16 *sub = OV015B_REG_SUB_BG0CNT_PTR;
    OvVu16 *main = OV015B_REG_MAIN_BG1CNT_PTR;
    unsigned int val;

    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_SlotObjPalPath), OV_PTR(WifiPlayB_0212F3CC_Copy, OV_U32(GX_LoadOBJPltt)));
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_SlotBgCharPath), OV_PTR(WifiPlayB_0212F3CC_Copy, OV_U32(GX_LoadBG2Char)));
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_SlotBgPalPath), OV_PTR(WifiPlayB_0212F3CC_Copy, OV_U32(GX_LoadBGPltt)));
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_SlotBgScrPath), OV_PTR(WifiPlayB_0212F3CC_Copy, OV_U32(GX_LoadBG2Scr)));
    g_WifiPlayB_SlotMenuCtx.owner->a = WifiPlayB_LoadAssetFile(WifiPlayB_FormatAssetPath(&pal), 0, 4);
    WifiPlayB_EnableVisiblePlanes(1, 16);
    sub[0] = (sub[0] & ~3) | 3;
    sub[1] = (sub[1] & ~3) | 3;
    main[0] = (main[0] & ~3) | 3;
    val = (main[1] & ~3) | 3;
    main[1] = val;
    return val;
}
