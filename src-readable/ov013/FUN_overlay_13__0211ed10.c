// FUN_overlay_13__0211ed10 - readable. matched: src/ov013/FUN_overlay_13__0211ed10.c
/* Emit the leave-wait-room event on cancel unless launch is in progress or a guest is locked in. */
#define OV_SELF_0211ed10
#include "psz_ov013.h"

int MpWaitRoomMenu_OnCancel(MpWaitRoomMenu *menu, MpMenuEvent *out_event)
{
    if (menu->wait_state == 3)
        return 0;
    if (menu->wait_state == 0 || menu->role_mode != 1) {
        out_event->event_type = 8;
        out_event->sub_code = 0;
        out_event->payload = menu->role_mode;
        return 1;
    }
    return 0;
}
