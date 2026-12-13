// FUN_overlay_4__0212cb30 - readable. matched: src/ov004/FUN_overlay_4__0212cb30.c
/* Handle B (back) and START (close menu) inputs when no screen fade is active. */
#define OV_SELF_0212CB30
#include "psz_ov004.h"

void FieldHud_PartyMenuCheckExit(void *unused_receiver)
{
    if (ScreenFade_IsAnyActive())return;
    if (Pad_IsRepeatPressed(2)) {
        StageAudio_PlayCue(0, 1, 0, 0, -1);
        G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 1, 1);
    }
    if (Pad_IsRepeatPressed(8)) {
        StageAudio_PlayCue(0, 4, 0, 0, -1);
        QuestTracker_SetRewardParams(G8InteractPrompt_Get(), 0, 0, 0);
        G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 0, 1);
    }
}
