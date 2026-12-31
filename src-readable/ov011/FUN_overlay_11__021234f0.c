// FUN_overlay_11__021234f0 - readable. matched: src/ov011/FUN_overlay_11__021234f0.c
/* Construct the character creation/Dressing Room confirmation dialog panel and set its prompt message. */
#define OV_SELF_021234F0
#include "psz_ov011.h"

void *CharCreate_ConfirmPanelCtor(void *panel)
{
    CharCreatePanelEvent confirm_ev;
    CharCreatePanelEvent cancel_ev;
    void *msg_table;

    SubBgMenu_Ctor(panel, 2);
    OV_VPTR_AT(panel, 0) = g_CharCreate_ConfirmPanelVtable;
    OV_S32_AT(panel, 0x6c) = 0;
    confirm_ev.type = 12;
    confirm_ev.id = 3;
    PairSlotTable_CopyEntry(panel, 0, &confirm_ev);
    cancel_ev.type = 7;
    cancel_ev.id = 2;
    PairSlotTable_CopyEntry(panel, 1, &cancel_ev);
    msg_table = MsgTableMgr_GetSlot(0);
    if (msg_table) {
        if (g_CharCreate_ModeFlags[1] != 1)
            SubMapText_DrawCentered(panel, MsgTable_LookupPair(msg_table, 2, 0));
        else
            SubMapText_DrawCentered(panel, MsgTable_LookupPair(msg_table, 2, 2));
    }
    return panel;
}
