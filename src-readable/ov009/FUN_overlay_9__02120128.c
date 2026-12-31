// FUN_overlay_9__02120128 - readable. matched: src/ov009/FUN_overlay_9__02120128.c
/* Clear the lobby-wait text surface and render the requested message table string centered on screen. */
#define OV_SELF_02120128
#include "psz_ov009.h"

void OptionMenu_LobbyWaitDrawMessage(char *menu, int group_id, int entry_idx)
{
    void *msg_slot;

    TextBoxCanvas_ClearSurface(menu + 16, 0);
    msg_slot = MsgTableMgr_GetSlot(0);
    if (msg_slot)
        TextLayer_DrawControlStr(menu + 16, MsgTable_LookupPair(msg_slot, group_id, entry_idx), 128, 0, 2);
}
