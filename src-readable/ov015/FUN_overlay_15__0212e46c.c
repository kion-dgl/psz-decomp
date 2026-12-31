// FUN_overlay_15__0212e46c - readable. matched: src/ov015/FUN_overlay_15__0212e46c.c
/* Load save-screen BG char/palette/screen assets and assign BG priorities. */
#define OV_SELF_0212E46C
#include "psz_ov015_b.h"

unsigned int WifiPlayB_LoadSaveScreenBg(void) {
    OvVu16 *h;
    unsigned int v;
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_SaveBgCharPath), OV_PTR(WifiPlayB_0212E46C_Copy, OV_U32(GX_LoadBG2Char)));
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_SaveBgPalPath), OV_PTR(WifiPlayB_0212E46C_Copy, OV_U32(GX_LoadBGPltt)));
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_SaveBgScrPath), OV_PTR(WifiPlayB_0212E46C_Copy, OV_U32(GX_LoadBG2Scr)));
    h=OV015B_REG_SUB_BG0CNT_PTR;
    h[0]=(h[0]&~3)|3;
    h[1]=(h[1]&~3)|3;
    h=OV015B_REG_MAIN_BG1CNT_PTR;
    h[0]=(h[0]&~3)|3;
    v=(h[1]&~3)|3;
    h[1]=v;
    return v;
}
