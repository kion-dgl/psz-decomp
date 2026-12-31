// FUN_overlay_15__0213062c - readable. matched: src/ov015/FUN_overlay_15__0213062c.c
/* Load setup-result screen BG map and set BG layer priorities. */
#define OV_SELF_0213062C
#include "psz_ov015_b.h"

unsigned int WifiPlayB_LoadSetupResultBg(void) {
    OvVu16 *sub=OV015B_REG_SUB_BG0CNT_PTR, *main=OV015B_REG_MAIN_BG1CNT_PTR;
    unsigned int value;
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_SetupResultBgScrPath), OV_PTR(WifiPlayB_0213062C_Copy, OV_U32(GX_LoadBG2Scr)));
    sub[0]=(sub[0]&~3)|3;
    sub[1]=(sub[1]&~3)|3;
    main[0]=(main[0]&~3)|3;
    value=(main[1]&~3)|3;
    main[1]=value;
    return value;
}
