// FUN_overlay_18__0211ed64 - readable. matched: src/ov018/FUN_overlay_18__0211ed64.c
/* Configure sub-screen BG3 registers and load the customization panel BG and sprite bank. */
#define OV_SELF_0211ED64
#include "psz_ov018.h"

void WirelessMenu_CustomizeLoadRes(int *panel)
{
    void *bg_asset, *sprite_asset;
    unsigned int plane_bits = (OV018_REG_DISPCNT_SUB & 0x1f00) >> 8;
    OV018_REG_DISPCNT_SUB = (OV018_REG_DISPCNT_SUB & 0xffffe0ff) | ((plane_bits | 8) << 8);
    OV018_REG_BG3CNT_SUB = (OV018_REG_BG3CNT_SUB & 0x43) | 0x490;
    bg_asset = g_WirelessMenu_CustomizeAssets[2];
    if (g_WirelessMenu_OptionsFlags.flags[1] == 1)
        bg_asset = g_WirelessMenu_CustomizeAssets[0];
    G2dBgLayer_LoadSync(panel + 1, bg_asset, 7, 4, 4);
    if (panel[17] == -1) {
        sprite_asset = g_WirelessMenu_CustomizeAssets[1];
        panel[17] = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), sprite_asset, sprite_asset, 2);
    }
}
