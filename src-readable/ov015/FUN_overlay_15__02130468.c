// FUN_overlay_15__02130468 - readable. matched: src/ov015/FUN_overlay_15__02130468.c
/* Load AOSS intro BG screen data and set BG layer priorities. */
#define OV_SELF_02130468
#include "psz_ov015_b.h"

unsigned int WifiPlayB_LoadAossIntroBg(void) {
    OvVu16 *sub=OV015B_REG_SUB_BG0CNT_PTR, *main=OV015B_REG_MAIN_BG1CNT_PTR;
    unsigned int value;
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_AossIntroBgScrPath), OV_PTR(WifiPlayB_02130468_Copy, OV_U32(GX_LoadBG2Scr)));
    sub[0]=(sub[0]&~3)|3;
    sub[1]=(sub[1]&~3)|3;
    main[0]=(main[0]&~3)|3;
    value=(main[1]&~3)|3;
    main[1]=value;
    return value;
}
