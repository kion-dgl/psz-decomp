// FUN_overlay_4__02129028 - readable. matched: src/ov004/FUN_overlay_4__02129028.c
/* Wait for confirm/cancel/START after a save error before exiting the save menu. */
#define OV_SELF_02129028
#include "psz_ov004.h"

void FieldHud_SaveMenuUpdateError(void *self)
{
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
