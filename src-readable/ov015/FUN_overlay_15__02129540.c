// FUN_overlay_15__02129540 - readable. matched: src/ov015/FUN_overlay_15__02129540.c
/* Configure BG priorities and load assets for the user-info screen. */
#define OV_SELF_02129540
#define OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_2
#include "psz_ov015_a.h"

unsigned int WifiPlayA_UserInfoScreenEnter(void) {
    OvVu16 *sub = OV015A_REG_BG0CNT_SUB, *main = OV015A_REG_BG0CNT_MAIN;
    unsigned int value;
    WifiPlayA_LoadAssetWithCallback(OV_VPTR(((unsigned int)g_WifiPlayA_UserInfoBgPath)),(WifiPlayA_Copy_02129540)((unsigned int)GX_LoadBG2Scr));
    sub[0]=(sub[0]&~3)|3;
    sub[1]=(sub[1]&~3)|3;
    main[0]=(main[0]&~3)|3;
    main[1]=(main[1]&~3)|3;
    value=(main[2]&~3)|3;
    main[2]=value;
    return value;
}
