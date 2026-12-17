// FUN_overlay_15__021301d8 - readable. matched: src/ov015/FUN_overlay_15__021301d8.c
/* Load connection-test BG graphics and set main/sub BG layer priorities. */
#define OV_SELF_021301D8
#include "psz_ov015_b.h"

unsigned int WifiPlayB_LoadConnTestBg(void) {
    OvVu16 *sub=OV015B_REG_SUB_BG0CNT_PTR, *main=OV015B_REG_MAIN_BG0CNT_PTR;
    unsigned int value;
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_ConnTestBgCharPath), OV_PTR(WifiPlayB_021301D8_Copy, OV_U32(GX_LoadBG2Char)));
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_ConnTestBgPalPath), OV_PTR(WifiPlayB_021301D8_Copy, OV_U32(GX_LoadBGPltt)));
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_ConnTestBgScrPath), OV_PTR(WifiPlayB_021301D8_Copy, OV_U32(GX_LoadBG2Scr)));
    sub[0]=(sub[0]&~3)|3;
    sub[1]=(sub[1]&~3)|3;
    main[0]=(main[0]&~3)|3;
    main[1]=(main[1]&~3)|3;
    value=(main[2]&~3)|3;
    main[2]=value;
    return value;
}
