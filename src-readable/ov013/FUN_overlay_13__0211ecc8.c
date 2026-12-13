// FUN_overlay_13__0211ecc8 - readable. matched: src/ov013/FUN_overlay_13__0211ecc8.c
/* Handle confirm input in the party wait room based on host/guest role and connection state. */
#define OV_SELF_0211ecc8
#include "psz_ov013.h"

int MpWaitRoomMenu_OnConfirm(MpWaitRoomMenu *menu, MpMenuEvent *out_event)
{
    int accepted = 0;

    switch (menu->wait_state) {
    case 0:
        if (menu->role_mode == 0)
            accepted = MpLobby_HasEnoughPeers();
        break;
    case 1:
        if (menu->role_mode == 0)
            accepted = 1;
        break;
    case 2:
        out_event->event_type = 8;
        out_event->sub_code = 0;
        out_event->payload = menu->role_mode;
        accepted = 1;
        break;
    case 3:
        break;
    }
    return accepted;
}
