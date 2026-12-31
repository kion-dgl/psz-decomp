// FUN_overlay_13__0211ea24 - readable. matched: src/ov013/FUN_overlay_13__0211ea24.c
/* Emit the host or join transition event for the currently selected lobby mode. */
#define OV_SELF_0211ea24
#include "psz_ov013.h"

int MpModeSelectMenu_OnConfirm(MpModeSelectMenu *menu, MpMenuEvent *out_event)
{
    switch (menu->selected) {
    case 0:
        out_event->event_type = 5;
        out_event->sub_code = 2;
        break;
    case 1:
        out_event->event_type = 4;
        out_event->sub_code = 1;
        break;
    }
    return 1;
}
