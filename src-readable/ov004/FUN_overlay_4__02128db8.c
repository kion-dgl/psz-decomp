// FUN_overlay_4__02128db8 - readable. matched: src/ov004/FUN_overlay_4__02128db8.c
/* Update the save confirmation Yes/No prompt and handle confirm, cancel, and START. */
#define OV_SELF_02128DB8
#include "psz_ov004.h"

void FieldHud_SaveMenuUpdateConfirm(int *self)
{
    if (Pad_IsRepeatPressed(64)&&self[3]) {
        StageAudio_PlayCue(0, 2, 0, 0, -1);
        self[3]=0;
    }
    if (Pad_IsRepeatPressed(128)&&self[3]==0) {
        StageAudio_PlayCue(0, 2, 0, 0, -1);
        self[3]=1;
    }
    FieldHud_SaveMenuDrawCursor(self);
    if (!ScreenFade_IsAnyActive()) {
        if (Pad_IsRepeatPressed(1)) {
            StageAudio_PlayCue(0, 0, 0, 0, -1);
            QuestTracker_ClearLockFlag(G8InteractPrompt_Get());
            if (self[3]==0)self[4]=2;
            else G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 1, 1);
        }
        if (FieldHud_SaveMenuIsCancelPressed(self)) {
            StageAudio_PlayCue(0, 1, 0, 0, -1);
            QuestTracker_SetLockFlag(G8InteractPrompt_Get());
            G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 1, 1);
        }
        if (FieldHud_SaveMenuIsStartPressed(self)) {
            StageAudio_PlayCue(0, 4, 0, 0, -1);
            QuestTracker_SetLockFlag(G8InteractPrompt_Get());
            QuestTracker_SetRewardParams(G8InteractPrompt_Get(), 0, 0, 0);
            G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 0, 1);
        }
    }
}
