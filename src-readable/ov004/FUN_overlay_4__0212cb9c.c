// FUN_overlay_4__0212cb9c - readable. matched: src/ov004/FUN_overlay_4__0212cb9c.c
/* Enumerate remote party slots and draw each member's name and connection status. */
#define OV_SELF_0212CB9C
#include "psz_ov004.h"

typedef struct FieldHud_PartyMenuDrawMemberList_PartyList {
    void *unk00;
    int unk04[6];
    int count;
    int unk20;
    int states[4];
} FieldHud_PartyMenuDrawMemberList_PartyList;

void FieldHud_PartyMenuDrawMemberList(FieldHud_PartyMenuDrawMemberList_PartyList *self) {
    void *manager = Gp2_MsgMgrGetInstance();
    const void *player;
    const void *label;
    int handle;
    int i;
    int y;

    if (!manager)
        return;
    handle = QuestTracker_GetActiveId(G8InteractPrompt_Get());
    self->count = 0;
    y = 2;
    for (i = 0; i < 4; i++) {
        int state;
        if (i == G10_LocalPlayerGetId())
            continue;
        player = G9PartySlot_GetState(i);
        if (!player)
            continue;
        state = NetSession_QueryPeerA(i);
        switch (state) {
            case 1:
                label = ResourceTable_LookupEntry(manager, handle, 6, 1);
                break;
            case 4:
                label = ResourceTable_LookupEntry(manager, handle, 6, 0);
                break;
            case 2:
            case 3:
                label = ResourceTable_LookupEntry(manager, handle, 6, 2);
                break;
            case 0:
                label = 0;
                break;
            default:
                label = 0;
                break;
        }
        if (state != self->states[i])
            TextBoxCanvas_ClearSurface(self->unk00, 0);
        TextLayer_DispatchStr(self->unk00, player, 0, y, 2);
        if (label)
            TextLayer_DrawControlStr(self->unk00, label, 80, y, 2);
        y += 24;
        self->states[i] = state;
        self->count++;
    }
}
