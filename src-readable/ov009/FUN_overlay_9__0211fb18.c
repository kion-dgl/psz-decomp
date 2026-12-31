// FUN_overlay_9__0211fb18 - readable. matched: src/ov009/FUN_overlay_9__0211fb18.c
/* Configure a confirmation dialog's button layout, action slots, and body text from a dialog record. */
#define OV_SELF_0211FB18
#include "psz_ov009.h"

void OptionMenu_ConfirmDialogLoadRecord(char *menu, int dialog_idx)
{
    int *dialog_rec = OptionMenu_GetDialogRecord(dialog_idx);
    int input_mask;
    OptionMenuPromptEntry primary_btn;
    OptionMenuPromptEntry secondary_btn;
    void *msg_slot = 0;
    short action_key;

    OV_S32_AT(menu, 108) = dialog_idx;
    OV_S32_AT(menu, 112) = dialog_rec[0];
    OV_S32_AT(menu, 116) = -1;
    input_mask = 7;
    switch (dialog_rec[1]) {
    case 2:
        if (dialog_rec[2] != -1) {
            RoomBudget_Init(menu, 1, 0);
            input_mask = 5;
        } else {
            RoomBudget_Init(menu, 0, 0);
            input_mask = 4;
        }
        break;
    case 0:
        RoomBudget_Init(menu, 2, 0);
        input_mask = 5;
        break;
    case 1:
        RoomBudget_Init(menu, 2, 1);
        input_mask = 5;
        break;
    }
    OV_S32_AT(menu, 104) = input_mask;
    PairSlotTable_CopyEntry(menu, 0, g_OptionMenu_EmptyPairSlot);
    PairSlotTable_CopyEntry(menu, 1, g_OptionMenu_EmptyPairSlot);
    action_key = OptionMenu_GetActionCode(dialog_rec[2]);
    primary_btn.kind = 7;
    primary_btn.key = action_key;
    if (!primary_btn.key)
        primary_btn.value = dialog_rec[3];
    PairSlotTable_CopyEntry(menu, 0, &primary_btn);
    if (OV9_ENUM_TEST(dialog_rec[1] != 2)) {
        action_key = OptionMenu_GetActionCode(dialog_rec[4]);
        secondary_btn.kind = 7;
        secondary_btn.key = action_key;
        if (!secondary_btn.key)
            secondary_btn.value = dialog_rec[5];
        PairSlotTable_CopyEntry(menu, 1, &secondary_btn);
    }
    msg_slot = MsgTableMgr_GetSlot(0);
    if (msg_slot) {
        if (dialog_rec[0] < 100)
            SubMapText_DrawCentered(menu, MsgTable_LookupPair(msg_slot, 8, OV_S32_AT(menu, 112) - 1));
        else if (dialog_rec[0] == 100)
            SubMapText_DrawCentered(menu, MsgTable_LookupPair(msg_slot, 8, 12));
        else
            SubMapText_DrawCentered(menu, MsgTable_LookupPair(msg_slot, 9, 8));
    }
}
