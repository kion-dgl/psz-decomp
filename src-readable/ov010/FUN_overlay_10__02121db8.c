// FUN_overlay_10__02121db8 - readable. matched: src/ov010/FUN_overlay_10__02121db8.c
/* Construct the sub-screen profile info card, loading BG3 graphics, sprites, and two text canvases. */
#define OV_SELF_02121DB8
#define OV10_ARM_CALLS
#include "psz_ov010.h"

void *WifiMenu_InfoCard_Ctor(char *card)
{
    WifiMenuCanvasDesc nameDesc, codeDesc;
    int tileOffset, spanX;
    void *assetName;

    OV_VPTR_AT(card, 0) = g_WifiMenu_InfoCardVtable;
    G2dBgLayer_Ctor(card + 4);
    OV_U32_AT(card, 8) = ~0u;
    PaletteFade_Ctor(card + 12);
    PaletteFade_Ctor(card + 72);
    OV_U32_AT(card, 132) = 0;
    G2_SetVisiblePlaneMask(8);
    WifiMenu_InfoCard_SetSubBg3Control(0, 1, 4, 4);
    G2dBgLayer_LoadSync(card + 4, g_WifiMenu_InfoCardBgName, 7, 4, 4);
    assetName = g_WifiMenu_InfoCardAssetName;
    OV_S32_AT(card, 8) = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), assetName, assetName, 2);
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    tileOffset = 1;
    nameDesc = g_WifiMenu_InfoCardNameCanvasDesc;
    nameDesc.words[0] = 1;
    TextCanvas_InitFromDesc(card + 12, &nameDesc);
    TextBoxCanvas_ClearSurface(card + 12, 0);
    spanX = TextBox_CalcTileSpan(card + 12, 200, 28);
    tileOffset += spanX * TextBox_CalcTileSpan(card + 12, 10, 48);
    codeDesc = g_WifiMenu_InfoCardCodeCanvasDesc;
    codeDesc.words[0] = tileOffset;
    TextCanvas_InitFromDesc(card + 72, &codeDesc);
    TextBoxCanvas_ClearSurface(card + 72, 0);
    return card;
}
