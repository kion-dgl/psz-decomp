// FUN_overlay_10__0212081c - readable. matched: src/ov010/FUN_overlay_10__0212081c.c
/* Deleting destructor for the Friend Code numeric keypad screen. */
#define OV_SELF_0212081C
#define OV10_ARM_CALLS
#include "psz_ov010.h"

void *WifiMenu_FcInput_DeletingDtor(int *fcInput)
{
    unsigned int byteCount;

    fcInput[0] = OV_S32(g_WifiMenu_FcInputVtable);
    TextBoxCanvas_ClearSurface(fcInput + 3, 0);
    PaletteFade_Reset(fcInput + 3);
    if (fcInput[2] != -1)
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), fcInput + 2);
    byteCount = OV_PTR(WifiMenuBgLayerRes *, fcInput[1])->charSize;
    AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(), byteCount);
    byteCount = OV_PTR(WifiMenuBgLayerRes *, fcInput[1])->screenSize;
    AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(), byteCount);
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 2);
    PaletteFade_NullCallback(fcInput + 3);
    UiV6_TouchMenuBaseDtor(fcInput + 1);
    psz_delete(fcInput);
    return fcInput;
}
