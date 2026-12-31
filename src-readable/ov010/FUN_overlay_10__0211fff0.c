// FUN_overlay_10__0211fff0 - readable. matched: src/ov010/FUN_overlay_10__0211fff0.c
/* Configure main BG1/BG3 registers, clear screen buffers, and load panel sprite sheets. */
#define OV_SELF_0211FFF0
#define OV10_ARM_CALLS
#include "psz_ov010.h"

#pragma opt_propagation off
void WifiMenu_Panel_InitGraphics(char *panel)
{
    int screenBase, charBase, sheetIdx;

    G2_SetVisiblePlaneMask(2);
    WifiMenu_Panel_SetMainBg1Control(0, 0, 4, 4, 0);
    AT1_MI_CpuFillFast(0, G10_GxMainBg1ScrPtr(), 0x800);
    charBase = 1;
    screenBase = 0;
    G2_SetVisiblePlaneMask(8);
    *OV10_REG_MAIN_BG3CNT = OV_U16((charBase << 2) | ((screenBase << 8) | (0x80 | (*OV10_REG_MAIN_BG3CNT & 0x43))));
    G2dBgLayer_LoadSync(panel + 4, g_WifiMenu_PanelBgName, 3, 0, 1);
    sheetIdx = 0;
    do {
        int byteOff = sheetIdx << 2;
        OV_S32_AT(OV_OFF_PTR(panel, byteOff), 128) = G10_GfxLoadSubAsset(
            G2dResMgr_GetInstance(),
            OV_VPTR_AT(g_WifiMenu_PanelSpriteNames, byteOff),
            g_WifiMenu_PanelAssetDir, 1);
        sheetIdx++;
    } while (sheetIdx < 2);
    AT1_MI_CpuFillFast(0, G10_GxMainBg1CharPtr(), 32);
}
