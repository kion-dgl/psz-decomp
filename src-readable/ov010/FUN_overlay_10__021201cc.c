// FUN_overlay_10__021201cc - readable. matched: src/ov010/FUN_overlay_10__021201cc.c
/* Render the status panel's header button and prompt box according to its display mode. */
#define OV_SELF_021201CC
#define OV10_ARM_CALLS
#include "psz_ov010.h"

void WifiMenu_StatusPanel_Render(char *panel)
{
    NNS_G2dPushMtx();
    WifiMenu_Panel_DrawRowButtons(panel, -1, 1);
    switch (OV_S32_AT(panel, 148)) {
    case 1:
        WifiMenu_Panel_DrawPromptBox(panel, -1);
        break;
    case 2:
        WifiMenu_Panel_DrawPromptBox(panel, 1);
        break;
    }
    NNS_G2dPopMtx();
}
