// FUN_overlay_10__0211fe40 - readable. matched: src/ov010/FUN_overlay_10__0211fe40.c
/* Destroy the common WifiMenu panel base, releasing canvases, sprite handles, and BG layers. */
#define OV_SELF_0211FE40
#include "psz_ov010.h"

void *WifiMenu_Panel_Dtor(unsigned char *panel)
{
    int slotIdx;

    OV_U32_AT(panel, 0) = OV_U32(g_WifiMenu_PanelVtable);
    TextBoxCanvas_ClearSurface(panel + 8, 0);
    PaletteFade_Reset(panel + 8);
    TextBoxCanvas_ClearSurface(panel + 68, 0);
    PaletteFade_Reset(panel + 68);
    for (slotIdx = 0; slotIdx < 2; slotIdx++) {
        if (OV_OFF_T(int, panel, 128)[slotIdx] != -1)
            G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), OV_OFF_T(int, panel, 128) + slotIdx);
    }
    WifiMenu_Panel_ReleaseGraphics(panel);
    PaletteFade_NullCallback(panel + 68);
    PaletteFade_NullCallback(panel + 8);
    UiV6_TouchMenuBaseDtor(panel + 4);
    return panel;
}
