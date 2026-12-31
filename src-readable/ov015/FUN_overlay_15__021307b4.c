// FUN_overlay_15__021307b4 - readable. matched: src/ov015/FUN_overlay_15__021307b4.c
/* Load error-notice BG screen map and set BG layer priorities. */
#define OV_SELF_021307B4
#include "psz_ov015_b.h"

unsigned int WifiPlayB_LoadErrorNoticeBg(void) {
    OvVu16 *sub=OV015B_REG_SUB_BG0CNT_PTR, *main=OV015B_REG_MAIN_BG0CNT_PTR;
    unsigned int value;
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_ErrorNoticeBgScrPath), OV_PTR(WifiPlayB_021307B4_Copy, OV_U32(GX_LoadBG2Scr)));
    sub[0]=(sub[0]&~3)|3;
    sub[1]=(sub[1]&~3)|3;
    main[0]=(main[0]&~3)|3;
    main[1]=(main[1]&~3)|3;
    value=(main[2]&~3)|3;
    main[2]=value;
    return value;
}
