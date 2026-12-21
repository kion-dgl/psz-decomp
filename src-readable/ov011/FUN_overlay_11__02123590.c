// FUN_overlay_11__02123590 - readable. matched: src/ov011/FUN_overlay_11__02123590.c
/* Handle Yes/No confirmation on the save dialog: commit the draft character on Yes or emit cancel event on No. */
#define OV_SELF_02123590
#include "psz_ov011.h"

int CharCreate_ConfirmPanelOnConfirm(char *panel, char *out_event)
{
    int handled = 0;
    if (!OV_S32_AT(panel, 108)) {
        if (!OV_S32_AT(panel, 4)) {
            void *msg_table;
            CharCreate_DraftCommitToSave(&g_CharCreate_Draft);
            OV_S32_AT(panel, 104) = 0;
            msg_table = MsgTableMgr_GetSlot(0);
            if (msg_table)
                SubMapText_DrawCentered(panel, MsgTable_LookupPair(msg_table, 0, 0));
            handled = 1;
            OV_S32_AT(panel, 108) = 1;
        } else {
            OV_S16_AT(out_event, 0) = OV_S16_AT(panel, 96);
            OV_S16_AT(out_event, 2) = OV_S16_AT(panel, 98);
            OV_S32_AT(out_event, 4) = OV_S32_AT(panel, 100);
            handled = 1;
        }
    }
    return handled;
}
