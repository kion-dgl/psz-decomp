// FUN_overlay_9__02120a38 - readable. matched: src/ov009/FUN_overlay_9__02120a38.c
/* Set the filter-menu phase, update its header banner text, and clear slot 0 preview on match. */
#define OV_SELF_02120A38
#include "psz_ov009.h"

void OptionMenu_FilterMenuSetPhase(int *menu, int next_phase)
{
    void *hud_state;

    menu[30] = next_phase;
    switch (next_phase) {
    case 0:
        OptionMenu_FilterMenuDrawHeader(menu, 0, MsgTableMgr_LookupEntry(0, 4, 0));
        break;
    case 1:
        OptionMenu_FilterMenuDrawHeader(menu, 0, MsgTableMgr_LookupEntry(0, 4, 1));
        break;
    case 2:
        OptionMenu_FilterMenuDrawHeader(menu, 0, MsgTableMgr_LookupEntry(0, 3, 7));
        hud_state = HudSys_GetGlobalState();
        if (hud_state)
            HudSlotGroup_ClearSlot(hud_state, 0);
        break;
    }
}
