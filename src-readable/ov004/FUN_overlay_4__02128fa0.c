// FUN_overlay_4__02128fa0 - readable. matched: src/ov004/FUN_overlay_4__02128fa0.c
/* Refresh profile summary after saving and wait for confirm/cancel/START to exit. */
#define OV_SELF_02128FA0
#include "psz_ov004.h"

void FieldHud_SaveMenuUpdateDone(void *self)
{
    FieldHud_SaveMenuReadProfile(self);
    if (Pad_IsRepeatPressed(1)||FieldHud_SaveMenuIsCancelPressed(self)) {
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
