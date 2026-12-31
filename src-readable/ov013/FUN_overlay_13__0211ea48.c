// FUN_overlay_13__0211ea48 - readable. matched: src/ov013/FUN_overlay_13__0211ea48.c
/* Emit the leave-lobby menu event when cancelling out of mode selection. */
#define OV_SELF_0211ea48
#include "psz_ov013.h"

int MpModeSelectMenu_OnCancel(MpModeSelectMenu *menu, MpMenuEvent *out_event)
{
    out_event->event_type = 11;
    out_event->sub_code = 3;
    return 1;
}
