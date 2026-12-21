// FUN_overlay_4__0212c778 - readable. matched: src/ov004/FUN_overlay_4__0212c778.c
/* Update the remote party member list, cursor, selection confirm, and exit input. */
#define OV_SELF_0212C778
#include "psz_ov004.h"

typedef struct {
    int pad0[3];
    int id;
    int pad1[7];
} FieldHud_PartyMenuUpdateList_Entry;
typedef struct {
    FieldHud_PartyMenuUpdateList_Entry entries[3];
    int tail;
} FieldHud_PartyMenuUpdateList_Snapshot;

void FieldHud_PartyMenuUpdateList(int *self) {
    FieldHud_PartyMenuUpdateList_Snapshot snap;
    void *base;
    int table;
    const signed char *text;
    QuestSlotList_Ctor(&snap);
    QuestTracker_CopyObjectives(G8InteractPrompt_Get(), &snap);
    if (self[7] > 0) {
        FieldHud_PartyMenuMoveCursor(self, self[7]);
        G9UiIcon_DrawAt(3, 0x11000, (263 + 24 * self[4]) << 12, self[2]);
        FieldHud_PartyMenuDrawMemberList(self);
        if (Pad_IsRepeatPressed(1)) {
            if (NetSession_QueryPeerA(snap.entries[self[4]].id) != 1)
                StageAudio_PlayCue(0, 5, 0, 0, -1);
            else {
                FieldHud_PartyMenuClearText(self);
                base = Gp2_MsgMgrGetInstance();
                if (base) {
                    table = QuestTracker_GetActiveId(G8InteractPrompt_Get());
                    text = ResourceTable_LookupEntry(base, table, 6, 3);
                    if (text) { TextLayer_DrawControlStr(OV_VPTR(self[0]), text, 25, 0, 2); self[8] = 1; }
                    text = ResourceTable_LookupEntry(base, table, 0, 14);
                    if (text) { TextLayer_DrawControlStr(OV_VPTR(self[0]), text, 95, 38, 2); self[8] = 1; }
                    text = ResourceTable_LookupEntry(base, table, 0, 15);
                    if (text) { TextLayer_DrawControlStr(OV_VPTR(self[0]), text, 97, 50, 2); self[8] = 1; }
                }
                FieldHud_PartyMenuSetState(self, 4);
            }
        }
    } else if (Pad_IsRepeatPressed(1))
        StageAudio_PlayCue(0, 5, 0, 0, -1);
    FieldHud_PartyMenuCheckExit(self);
}
