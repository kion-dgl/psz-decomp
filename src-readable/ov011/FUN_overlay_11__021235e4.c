// FUN_overlay_11__021235e4 - readable. matched: src/ov011/FUN_overlay_11__021235e4.c
/* Update the confirmation dialog, waiting for async save completion before emitting the exit event. */
#define OV_SELF_021235E4
#define OV011_MODEFLAGS_STRUCT
#include "psz_ov011.h"

int CharCreate_ConfirmPanelUpdate(int *panel, CharCreatePanelEvent *out_event)
{
    int handled = 0;
    if (panel[27] == 0)
        handled = SubMapHud_RenderStatusIcons(panel, out_event);
    else if (panel[27] == 1) {
        if (!Gp3_SaveMgrIsBusy(EquipBag_GetInstance())) {
            void *msg_table = MsgTableMgr_GetSlot(0);
            if (msg_table)
                SubMapText_DrawCentered(panel, MsgTable_LookupPair(msg_table, 0, 1));
            out_event->type = 12;
            out_event->id = 3;
            g_CharCreate_ModeFlags.return_mode = 2;
            panel[27] = 2;
            handled = 1;
            g_CharCreate_ModeFlags.is_dressing_room = 0;
        }
    }
    return handled;
}
