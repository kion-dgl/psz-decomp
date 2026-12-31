// FUN_overlay_13__0211eef4 - readable. matched: src/ov013/FUN_overlay_13__0211eef4.c
/* Clear the party wait room status canvas and draw a localized message table entry onto it. */
#define OV_SELF_0211eef4
#include "psz_ov013.h"

void MpWaitRoomMenu_SetStatusText(MpWaitRoomMenu *menu, int msg_group, int msg_index)
{
    void *msg_slot;

    TextBoxCanvas_ClearSurface(&menu->status_box, 0);
    msg_slot = MsgTableMgr_GetSlot(0);
    if (msg_slot)
        TextLayer_DrawControlStr(&menu->status_box, MsgTable_LookupPair(msg_slot, msg_group, msg_index), 128, 0, 2);
}
