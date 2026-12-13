// FUN_overlay_13__0211e838 - readable. matched: src/ov013/FUN_overlay_13__0211e838.c
/* Emit the return-to-mode-select event when cancelling out of the room browser. */
#define OV_SELF_0211e838
#include "psz_ov013.h"

int MpRoomListMenu_OnCancel(MpRoomListMenu *menu, MpMenuEvent *out_event)
{
    out_event->event_type = 4;
    out_event->sub_code = 0;
    out_event->payload = 1;
    return 1;
}
