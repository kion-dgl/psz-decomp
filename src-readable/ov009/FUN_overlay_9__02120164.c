// FUN_overlay_9__02120164 - readable. matched: src/ov009/FUN_overlay_9__02120164.c
/* Select and draw the active lobby-wait ticker message for the given toggle slot and reset its timer. */
#define OV_SELF_02120164
#include "psz_ov009.h"

void OptionMenu_LobbyWaitSelectMessage(int *menu, int toggle_slot)
{
    if (toggle_slot < 0 || toggle_slot >= 2)
        return;
    if (menu[2] == 0) {
        if (menu[1] == 0 && NetSession_GetMaxPeerCount() < 2) {
            menu[20] = toggle_slot;
            OptionMenu_LobbyWaitDrawMessage(menu, g_OptionMenu_HostWaitMsgPairs[toggle_slot].group,
                                            g_OptionMenu_HostWaitMsgPairs[toggle_slot].index);
            menu[19] = 90;
            return;
        }
        if (menu[1] == 1 && menu[3]) {
            menu[20] = toggle_slot;
            OptionMenu_LobbyWaitDrawMessage(menu, g_OptionMenu_GuestWaitMsgPairs[toggle_slot].group,
                                            g_OptionMenu_GuestWaitMsgPairs[toggle_slot].index);
            menu[19] = 90;
            return;
        }
    }
    if (menu[2] >= 0 && menu[2] < 4) {
        menu[20] = toggle_slot;
        if (menu[1] == 0)
            OptionMenu_LobbyWaitDrawMessage(menu, 3, g_OptionMenu_HostPhaseMsgIds[menu[2]][menu[20]]);
        else
            OptionMenu_LobbyWaitDrawMessage(menu, 3, g_OptionMenu_GuestPhaseMsgIds[menu[2]][menu[20]]);
    }
    menu[19] = 90;
}
