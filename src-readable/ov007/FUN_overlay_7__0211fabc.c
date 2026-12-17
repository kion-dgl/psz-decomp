// FUN_overlay_7__0211fabc - readable. matched: src/ov007/FUN_overlay_7__0211fabc.c
/* Configure main BG1/BG3 registers, load background asset, allocate menu sprites, and clear char 0. */
#define OV_SELF_0211FABC
#define OV007_ARM_HELPERS
#include "psz_ov007.h"

#pragma opt_propagation off
void ResultScreen_ActionMenuInitGfx(char *menu)
{
    int screen_base;
    int char_base;
    int slot_idx;

    G2_SetVisiblePlaneMask(2);
    ResultScreen_SetMainBg1Control(0, 0, 4, 4, 0);
    AT1_MI_CpuFillFast(0, G10_GxMainBg1ScrPtr(), 0x800);
    char_base = 1;
    screen_base = 0;
    G2_SetVisiblePlaneMask(8);
    OV007_REG_MAIN_BG3CNT = OV_U16((char_base << 2) | ((screen_base << 8) | (0x80 | (OV007_REG_MAIN_BG3CNT & 0x43))));
    G2dBgLayer_LoadSync(menu + 16, g_ResultScreen_ActionMenuBgPath, 3, 0, 1);
    slot_idx = 0;
    do {
        int byte_off = slot_idx << 2;
        OV_S32_AT(menu + byte_off, 140) = G10_GfxLoadSubAsset(
            G2dResMgr_GetInstance(),
            OV_U32_AT(g_ResultScreen_SpriteAssetIds, byte_off),
            g_ResultScreen_SpriteBankId,
            1);
        slot_idx++;
    } while (slot_idx < 2);
    AT1_MI_CpuFillFast(0, G10_GxMainBg1CharPtr(), 32);
}
