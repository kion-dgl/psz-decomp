// FUN_overlay_18__02122c8c - readable. matched: src/ov018/FUN_overlay_18__02122c8c.c
/* Handle confirm input on the confirmation panel, locking on Yes or emitting the No event. */
#define OV_SELF_02122C8C
#include "psz_ov018.h"

int WirelessMenu_ConfirmPanelOnConfirm(WirelessMenuConfirmPanel *panel, WirelessMenuEvent *out_event)
{
    int handled = 0;
    if (!panel->locked) {
        if (!panel->selected_index) {
            void *msg_slot;
            panel->cursor_visible = 0;
            msg_slot = MsgTableMgr_GetSlot(0);
            if (msg_slot)
                SubMapText_DrawCentered(panel, MsgTable_LookupPair(msg_slot, 0, 0));
            panel->locked = 1;
            return 1;
        }
        out_event->action = panel->confirm_action;
        out_event->target = panel->confirm_target;
        out_event->extra = panel->confirm_param;
        handled = 1;
    }
    return handled;
}
