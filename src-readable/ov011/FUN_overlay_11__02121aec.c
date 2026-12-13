// FUN_overlay_11__02121aec - readable. matched: src/ov011/FUN_overlay_11__02121aec.c
/* Load the sub-screen BG3 image and UI sprite bank for the appearance customization panel. */
#define OV_SELF_02121AEC
#include "psz_ov011.h"

void CharCreate_CustomizeInitGraphics(CharCreateCustomizePanel *panel)
{
    void *bg_res;
    void *spr_res;
    unsigned int disp_layers = (*OV011_REG_DISPCNT_SUB & 0x1f00u) >> 8;

    *OV011_REG_DISPCNT_SUB = (*OV011_REG_DISPCNT_SUB & 0xffffe0ffu) | ((disp_layers | 8u) << 8);
    *OV011_REG_BG3CNT_SUB = (*OV011_REG_BG3CNT_SUB & 0x43u) | 0x490u;
    bg_res = g_CharCreate_CustomizeResPaths[2];
    if (g_CharCreate_ModeFlags[1] == 1)
        bg_res = g_CharCreate_CustomizeResPaths[0];
    G2dBgLayer_LoadSync(&panel->bg_layer_ctx, bg_res, 7, 4, 4);
    if (panel->sprite_handle == -1) {
        spr_res = g_CharCreate_CustomizeResPaths[1];
        panel->sprite_handle = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), spr_res, spr_res, 2);
    }
}
