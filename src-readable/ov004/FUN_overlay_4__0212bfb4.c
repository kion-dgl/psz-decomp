// FUN_overlay_4__0212bfb4 - readable. matched: src/ov004/FUN_overlay_4__0212bfb4.c
/* Populate quest info title and up to three objective/reward text lines. */
#define OV_SELF_0212BFB4
#include "psz_ov004.h"

void FieldHud_QuestInfoDrawText(int *panel)
{
    void *msg_mgr;
    const signed char *label;
    FieldHudQuestSnap snap;
    int idx;

    if (panel[10] == 0) {
        if (panel[0]) {
            TextBoxCanvas_ClearSurface(OV_VPTR(panel[0]), 0);
            msg_mgr = Gp2_MsgMgrGetInstance();
            if (msg_mgr) {
                if (panel[9] == 0)
                    label = ResourceTable_LookupEntry(msg_mgr, QuestTracker_GetActiveId(G8InteractPrompt_Get()), 0, 37);
                else
                    label = ResourceTable_LookupEntry(msg_mgr, QuestTracker_GetActiveId(G8InteractPrompt_Get()), 0, 35);
                if (label)
                    TextLayer_DrawControlStr(OV_VPTR(panel[0]), label, 0, 0, 2);
            }
        }
        panel[10] = 1;
    }
    if (panel[11] == 0) {
        if (panel[1]) {
            TextBoxCanvas_ClearSurface(OV_VPTR(panel[1]), 0);
            if (G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance()))
                TextLayer_DrawControlStr(OV_VPTR(panel[1]), SaveMgr_GetActiveRecord(EquipBag_GetInstance()) + 2, 0, 0, 2);
            QuestSlotList_Ctor(&snap);
            QuestTracker_CopyObjectives(G8InteractPrompt_Get(), &snap);
            if (snap.v[33] <= 3 && snap.v[33] > 0) {
                for (idx = 0; idx < snap.v[33]; idx++)
                    TextLayer_DispatchStr(OV_VPTR(panel[1]), OV_CPTR(&snap) + 44 * idx + 28, 0, 12 * (idx + 1), 2);
            }
        }
        panel[11] = 1;
    }
}
