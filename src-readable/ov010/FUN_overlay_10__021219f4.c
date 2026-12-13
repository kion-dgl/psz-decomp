// FUN_overlay_10__021219f4 - readable. matched: src/ov010/FUN_overlay_10__021219f4.c
/* Render the 3-row profile menu or its saving prompt box and sync the submenu cursor. */
#define OV_SELF_021219F4
#include "psz_ov010.h"

int WifiMenu_ProfileMenu_Update(char *menu)
{
    if (OV_S32_AT(menu, 160) == 0) {
        NNS_G2dPushMtx();
        WifiMenu_Panel_DrawRowButtons(menu, OV_S32_AT(menu, 148), 3);
        NNS_G2dPopMtx();
    } else if (OV_S32_AT(menu, 160) == 1) {
        NNS_G2dPushMtx();
        WifiMenu_Panel_DrawPromptBox(menu, -1);
        NNS_G2dPopMtx();
    }
    WifiMenu_SetSubmenuCursor(OV_S32_AT(menu, 148));
    return 0;
}
