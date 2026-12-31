// FUN_overlay_15__0212c84c - readable. matched: src/ov015/FUN_overlay_15__0212c84c.c
/* Configure BG layers and load assets for the WFC error screen. */
#define OV_SELF_0212C84C
#define OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_9
#include "psz_ov015_a.h"

unsigned int WifiPlayA_ErrorScreenEnter(void) {
    OvVu16 *sub = OV015A_REG_BG0CNT_SUB, *main = OV015A_REG_BG0CNT_MAIN;
    unsigned int value;
    WifiPlayA_LoadAssetWithCallback(OV_VPTR(((unsigned int)g_WifiPlayA_ErrorScreenBgPath)),(WifiPlayA_Copy_0212C84C)((unsigned int)GX_LoadBG2Scr));
    sub[0]=(sub[0]&~3)|3;
    sub[1]=(sub[1]&~3)|3;
    main[0]=(main[0]&~3)|3;
    main[1]=(main[1]&~3)|3;
    value=(main[2]&~3)|3;
    main[2]=value;
    return value;
}
