// FUN_overlay_4__021268c0 - readable. matched: src/ov004/FUN_overlay_4__021268c0.c
/* Close the entire field menu on START press and clear quest reward state. */
#define OV_SELF_021268C0
#include "psz_ov004.h"

void FieldHud_ItemMenuCheckStartExit(int *p)
{
    if (Pad_IsRepeatPressed(8)) {
        StageAudio_PlayCue(0, 4, 0, 0, -1);
        QuestTracker_SetRewardParams(G8InteractPrompt_Get(), 0, 0, 0);
        G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 0, 1);
        p[47]|=16;
    }
}
