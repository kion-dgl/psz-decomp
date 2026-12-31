// FUN_overlay_10__0211fc88 - readable. matched: src/ov010/FUN_overlay_10__0211fc88.c
/* Construct the common WifiMenu panel base with title and body text canvases sized for rowCount. */
#define OV_SELF_0211FC88
#define OV10_ARM_CALLS
#include "psz_ov010.h"

void *WifiMenu_Panel_Ctor(unsigned int *panel, int rowCount)
{
    int slotIdx;

    panel[0] = OV_U32(g_WifiMenu_PanelVtable);
    G2dBgLayer_Ctor(panel + 1);
    PaletteFade_Ctor(panel + 2);
    PaletteFade_Ctor(panel + 17);
    FbMem_ZeroBytes(panel + 32, 8);
    panel[34] = 1;
    panel[35] = 0;
    for (slotIdx = 0; slotIdx < 2; slotIdx++)
        panel[32 + slotIdx] = -1;
    WifiMenu_Panel_InitGraphics(panel);
    WifiMenu_Panel_InitTextCanvas(panel, panel + 2, 8, 32, 120, OV_U32(rowCount) << 4, 521);
    if (rowCount <= 2) {
        WifiMenu_Panel_InitTextCanvas(panel, panel + 17, 28, 64, 200, 60, 529);
        panel[35] = 60;
    } else {
        WifiMenu_Panel_InitTextCanvas(panel, panel + 17, 28, 84, 200, 20, 529);
        panel[35] = 20;
    }
    return panel;
}
