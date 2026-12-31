// FUN_overlay_13__0211e81c - readable. matched: src/ov013/FUN_overlay_13__0211e81c.c
/* Emit the join-room menu event when the selected room index is within the active room count. */
#define OV_SELF_0211e81c
#include "psz_ov013.h"

int MpRoomListMenu_OnConfirm(MpRoomListMenu *menu, MpMenuEvent *out_event)
{
    if (menu->selected >= 0 && menu->selected < menu->room_count) {
        out_event->event_type = 5;
        out_event->sub_code = 3;
        return 1;
    }
    return 0;
}
