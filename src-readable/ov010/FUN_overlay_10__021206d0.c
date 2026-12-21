// FUN_overlay_10__021206d0 - readable. matched: src/ov010/FUN_overlay_10__021206d0.c
/* Construct the 12-digit Friend Code numeric keypad screen and check roster capacity. */
#define OV_SELF_021206D0
#define OV10_ARM_CALLS
#include "psz_ov010.h"

void *WifiMenu_FcInput_Ctor(char *fcInput)
{
    WifiMenuCanvasDesc canvasDesc;
    void *assetName;

    OV_VPTR_AT(fcInput, 0) = g_WifiMenu_FcInputVtable;
    G2dBgLayer_Ctor(fcInput + 4);
    OV_U32_AT(fcInput, 8) = ~0u;
    PaletteFade_Ctor(fcInput + 12);
    OV_U32_AT(fcInput, 72) = 0;
    OV_U32_AT(fcInput, 76) = 0;
    OV_U16_AT(fcInput, 80) = 0;
    OV_U16_AT(fcInput, 82) = 0;
    OV_U32_AT(fcInput, 84) = 0;
    FbMem_ZeroBytes(fcInput + 88, 12);
    WifiMenu_FcInput_ClearDigits(fcInput);
    G2_SetVisiblePlaneMask(8);
    WifiMenu_FcInput_SetSubBg3Control(0, 1, 4, 4);
    G2dBgLayer_LoadSync(fcInput + 4, g_WifiMenu_FcBgName, 7, 4, 4);
    assetName = g_WifiMenu_FcAssetName;
    OV_S32_AT(fcInput, 8) = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), assetName, assetName, 2);
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    canvasDesc = g_WifiMenu_FcCanvasDesc;
    TextCanvas_InitFromDesc(fcInput + 12, &canvasDesc);
    TextBoxCanvas_ClearSurface(fcInput + 12, 0);
    WifiMenu_FcInput_RedrawDigits(fcInput);
    if (FriendRoster_CountActive() >= 64)
        OV_U32_AT(fcInput, 72) = 3;
    WifiMenu_FcInput_RefreshPrompt(fcInput);
    return fcInput;
}
