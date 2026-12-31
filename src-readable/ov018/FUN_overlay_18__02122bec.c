// FUN_overlay_18__02122bec - readable. matched: src/ov018/FUN_overlay_18__02122bec.c
/* Construct the final creation confirmation sub-BG menu and display its prompt message. */
#define OV_SELF_02122BEC
#include "psz_ov018.h"

void *WirelessMenu_ConfirmPanelCtor(void *panel)
{
    WirelessMenuEvent yes_ev, no_ev;
    void *msg_slot;
    SubBgMenu_Ctor(panel, 2);
    OV_VPTR_AT(panel, 0) = g_WirelessMenu_ConfirmPanelVtable;
    OV_S32_AT(panel, 108) = 0;
    yes_ev.action = 12;
    yes_ev.target = 3;
    PairSlotTable_CopyEntry(panel, 0, &yes_ev);
    no_ev.action = 7;
    no_ev.target = 2;
    PairSlotTable_CopyEntry(panel, 1, &no_ev);
    msg_slot = MsgTableMgr_GetSlot(0);
    if (msg_slot) {
        if (g_WirelessMenu_OptionsFlags.flags[1] != 1)
            SubMapText_DrawCentered(panel, MsgTable_LookupPair(msg_slot, 2, 0));
        else
            SubMapText_DrawCentered(panel, MsgTable_LookupPair(msg_slot, 2, 2));
    }
    return panel;
}
