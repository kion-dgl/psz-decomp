// FUN_overlay_14__02120ad0 - readable. matched: src/ov014/FUN_overlay_14__02120ad0.c
/* Handle confirm input across delete-warning, save-clear, and completion confirmation states. */
#define OV_SELF_02120AD0
#include "psz_ov014.h"

int MainMenu_ConfirmPanelOnConfirm(MainMenuConfirmPanel *panel, unsigned short *out_event)
{
    int handled = 0;
    unsigned int state = OV_U32(panel->dialog_state);
    unsigned int choice = OV_U32(panel->selected_idx);

    switch (state) {
    case 0:
        if (choice == 0u) {
            panel->dialog_state = 1;
            MainMenu_ConfirmPanelSetMsg(panel, MsgTableMgr_LookupEntry(0, 1, 7));
            panel->option_count = 2;
            panel->selected_idx = 1;
        } else if (choice == 1u) {
            out_event[0] = 4;
            out_event[1] = 2;
        }
        handled = 1;
        break;
    case 1:
        if (choice == 0u) {
            SaveMgr_ClearSaveBody(EquipBag_GetInstance());
            SaveMgr_StartSlotRead(EquipBag_GetInstance());
            panel->dialog_state = 2;
            MainMenu_ConfirmPanelSetMsg(panel, MsgTableMgr_LookupEntry(0, 1, 2));
        } else if (choice == 1u) {
            out_event[0] = 4;
            out_event[1] = 2;
        }
        handled = 1;
        break;
    case 3:
        out_event[0] = 4;
        out_event[1] = 0;
        handled = 1;
        break;
    case 5:
        out_event[0] = 4;
        out_event[1] = 2;
        handled = 1;
        break;
    }
    return handled;
}
