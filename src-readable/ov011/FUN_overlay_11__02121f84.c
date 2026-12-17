// FUN_overlay_11__02121f84 - readable. matched: src/ov011/FUN_overlay_11__02121f84.c
/* Configure sub BG3 and load the 4 sprite banks for the race and class selection panel. */
#define OV_SELF_02121F84
#include "psz_ov011.h"

void CharCreate_RaceClassInitGraphics(CharCreateRaceClassPanel *panel)
{
    int bank_idx;
    unsigned int disp_layers = (*OV011_REG_DISPCNT_SUB & 0x1f00u) >> 8;

    *OV011_REG_DISPCNT_SUB = (*OV011_REG_DISPCNT_SUB & 0xffffe0ffu) | ((disp_layers | 8u) << 8);
    *OV011_REG_BG3CNT_SUB = (*OV011_REG_BG3CNT_SUB & 0x43u) | 0x490u;
    G2dBgLayer_LoadSync(&panel->bg_layer_ctx, g_CharCreate_RaceBgPath[0], 7, 4, 4);
    for (bank_idx = 0; bank_idx < 4; bank_idx++) {
        if (panel->sprite_handles[bank_idx] == -1) {
            panel->sprite_handles[bank_idx] = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),
                                                                  g_CharCreate_RaceSpritePaths[bank_idx],
                                                                  g_CharCreate_RaceClassConfig[0], 2);
        }
    }
}
