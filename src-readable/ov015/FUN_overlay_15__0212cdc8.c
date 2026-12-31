// FUN_overlay_15__0212cdc8 - readable. matched: src/ov015/FUN_overlay_15__0212cdc8.c
/* Load backgrounds, palettes, and row sprites for manual settings. */
#define OV_SELF_0212CDC8
#define OV015A_V_GX_LOADBG2CHAR_2
#define OV015A_V_GX_LOADBGPLTT_2
#define OV015A_V_GX_LOADOBJPLTT_1
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_1
#define OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_10
#define OV015A_V_WIFIPLAYB_ASSETLOADDECOMPRESS_3
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsLoadAssets(void)
{
    char first[23] = "char/jb3ListBack.nsc.l";
    char second[21] = "char/ybBgStep2.ncl.l";
    char third[22] = "char/ybBgStep21.ncl.l";
    void *resource;
    char *owner;
    OvVu16 *reg;
    reg = OV015A_REG_BG2CNT_MAIN;
    *reg=(*reg&0x43)|0xe18;
    WifiPlayA_LoadAssetWithCallback("char/ybObjKb.ncl.l",GX_LoadOBJPltt);
    WifiPlayA_LoadAssetWithCallback("char/jbBgStep2.ncg.l",GX_LoadBG3Char);
    WifiPlayA_LoadAssetWithCallback("char/jbBgStep21.ncg.l",GX_LoadBG2Char);
    WifiPlayA_LoadAssetWithCallback(second,GX_LoadBGPltt);
    WifiPlayA_LoadAssetWithCallback("char/jb3List.nsc.l",GX_LoadBG3Scr);
    resource=WifiPlayB_AssetLoadDecompress(WifiPlayA_ResolveLocalizedPath(first),0,4);
    owner=g_WifiPlayA_ManualSettingsState[2];
    OV_VPTR_AT(owner, 8)=resource;
    owner=g_WifiPlayA_ManualSettingsState[2];
    WifiPlayB_FadeStart(OV_VPTR_AT(owner, 8));
    WifiPlayB_FadeIsBusy();
    resource=WifiPlayB_AssetLoadDecompress(WifiPlayA_ResolveLocalizedPath(second),0,4);
    OV_VPTR_AT(g_WifiPlayA_ManualSettingsState[2], 12)=resource;
    resource=WifiPlayB_AssetLoadDecompress(WifiPlayA_ResolveLocalizedPath(third),0,4);
    OV_VPTR_AT(g_WifiPlayA_ManualSettingsState[2], 16)=resource;
    reg = OV015A_REG_BG0CNT_SUB;
    reg[0]=(reg[0]&~3)|3;
    reg[1]=(reg[1]&~3)|3;
    reg = OV015A_REG_BG0CNT_MAIN;
    reg[0]=(reg[0]&~3)|3;
    reg[1]=(reg[1]&~3)|2;
    reg[2]=(reg[2]&~3)|3;
    reg[3]=(reg[3]&~3)|2;
}
