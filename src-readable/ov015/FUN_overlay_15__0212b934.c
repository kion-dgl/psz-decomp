// FUN_overlay_15__0212b934 - readable. matched: src/ov015/FUN_overlay_15__0212b934.c
/* Configure BG layers and load assets for the SSID/WEP input screen. */
#define OV_SELF_0212B934
#define OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_7
#include "psz_ov015_a.h"

unsigned int WifiPlayA_TextInputScreenEnter(void) {
    OvVu16 *sub = OV015A_REG_BG0CNT_SUB, *main = OV015A_REG_BG0CNT_MAIN;
    unsigned int value;
    WifiPlayA_LoadAssetWithCallback(OV_VPTR(((unsigned int)g_WifiPlayA_TextInputBgPathA)),(WifiPlayA_Copy_0212B934)((unsigned int)GX_LoadOBJPltt));
    WifiPlayA_LoadAssetWithCallback(OV_VPTR(((unsigned int)g_WifiPlayA_TextInputBgPathB)),(WifiPlayA_Copy_0212B934)((unsigned int)GX_LoadBG2Char));
    WifiPlayA_LoadAssetWithCallback(OV_VPTR(((unsigned int)g_WifiPlayA_TextInputBgPathC)),(WifiPlayA_Copy_0212B934)((unsigned int)GX_LoadBGPltt));
    WifiPlayA_LoadAssetWithCallback(OV_VPTR(((unsigned int)g_WifiPlayA_TextInputBgPathD)),(WifiPlayA_Copy_0212B934)((unsigned int)GX_LoadBG2Scr));
    sub[0]=(sub[0]&~3)|3;
    sub[1]=(sub[1]&~3)|3;
    main[0]=(main[0]&~3)|2;
    main[1]=(main[1]&~3)|3;
    value=(main[2]&~3)|3;
    main[2]=value;
    return value;
}
