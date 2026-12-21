// FUN_overlay_4__0212ad3c - readable. matched: src/ov004/FUN_overlay_4__0212ad3c.c
/* Update the return-to-city / quit prompt and dispatch confirm, cancel, or START. */
#define OV_SELF_0212AD3C
#include "psz_ov004.h"

void FieldHud_QuitMenuUpdate(int *self)
{
    void *actor;
    FieldHud_QuitMenuMoveCursor(self);
    FieldHud_QuitMenuDrawCursor(self);
    if (FieldHud_QuitMenuCheckCancel(self)) {
        G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 1, 1);
        return;
    }
    if (FieldHud_QuitMenuCheckStart(self)) {
        QuestTracker_SetRewardParams(G8InteractPrompt_Get(), 0, 0, 0);
        G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 0, 1);
        return;
    }
    if (Pad_IsRepeatPressed(1)) {
        actor=G8InteractPrompt_Get();
        if (actor) {
            StageAudio_PlayCue(0, 0, 0, 0, -1);
            self[0]=2;
            if (self[1]==0) {
                QuestTracker_SetLockFlag(actor);
                QuestTracker_ClearAbortFlag(actor);
                QuestTracker_SetRewardParams(actor, 0, 0, 0);
                QuestTracker_SetEventPending(actor);
            } else {
                QuestTracker_SetLockFlag(actor);
                G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 1, 1);
            }
        }
    }
}
