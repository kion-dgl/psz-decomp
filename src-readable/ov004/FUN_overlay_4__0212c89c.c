// FUN_overlay_4__0212c89c - readable. matched: src/ov004/FUN_overlay_4__0212c89c.c
/* Update the party action confirmation Yes/No prompt and execute on confirm. */
#define OV_SELF_0212C89C
#include "psz_ov004.h"

typedef struct {
    int pad[3];
    struct { int v[11]; } entries[2];
    int tail[9];
} FieldHud_PartyMenuUpdateConfirm_Snapshot;

void FieldHud_PartyMenuUpdateConfirm(int *self)
{
    FieldHud_PartyMenuUpdateConfirm_Snapshot snap;
    QuestSlotList_Ctor(&snap);
    QuestTracker_CopyObjectives(G8InteractPrompt_Get(), &snap);
    FieldHud_PartyMenuToggleConfirm(self);
    G9UiIcon_DrawAt(1, 0x2d000, (303 + 12 * self[5]) << 12, self[2]);
    G9UiIcon_DrawAt(0, 0x2c000, 0xff000, self[2]);
    if (Pad_IsRepeatPressed(1)) {
        StageAudio_PlayCue(0, 0, 0, 0, -1);
        if (self[5]) {
            FieldHud_PartyMenuClearText(self);
            FieldHud_PartyMenuSetState(self, 2);
            return;
        }
        FieldHud_PartyMenuClearText(self);
        if (NetSession_QueryPeerB(snap.entries[self[4]].v[0])) FieldHud_PartyMenuSetState(self, 2);
        else FieldHud_PartyMenuSetState(self, 6);
    }
    if (Pad_IsRepeatPressed(2)) {
        FieldHud_PartyMenuClearText(self);
        FieldHud_PartyMenuSetState(self, 2);
        return;
    }
    if (Pad_IsRepeatPressed(8)) {
        StageAudio_PlayCue(0, 4, 0, 0, -1);
        G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 0, 1);
    }
}
