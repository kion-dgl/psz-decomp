// FUN_overlay_10__021205a4 - readable. matched: src/ov010/FUN_overlay_10__021205a4.c
/* Render the friend-action menu, sync its cursor index, and apply pending phase switches. */
#define OV_SELF_021205A4
#include "psz_ov010.h"

int WifiMenu_FriendAction_Update(char *menu)
{
    unsigned int nextPhase;

    if (OV_U32_AT(menu, 164) == 0) {
        NNS_G2dPushMtx();
        WifiMenu_Panel_DrawRowButtons(menu, OV_S32_AT(menu, 148), OV_S32_AT(menu, 152));
        NNS_G2dPopMtx();
    } else {
        NNS_G2dPushMtx();
        WifiMenu_Panel_DrawRowButtons(menu, -1, 1);
        WifiMenu_Panel_DrawPromptBox(menu, OV_S32_AT(menu, 148));
        NNS_G2dPopMtx();
    }
    WifiMenu_SetSubmenuCursor(OV_U32_AT(menu, 148));
    nextPhase = OV_U32_AT(menu, 172);
    if (nextPhase != OV_U32_AT(menu, 164)) {
        if (nextPhase == 0)
            WifiMenu_FriendAction_ShowOptions(menu);
        else if (nextPhase == 1)
            WifiMenu_FriendAction_ShowDelete(menu);
    }
    return 0;
}
