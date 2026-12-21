// FUN_overlay_4__02123528 - readable. matched: src/ov004/FUN_overlay_4__02123528.c
/* Play close SFX, reset quest reward params, and request exit from the equip menu. */
#define OV_SELF_02123528
#include "psz_ov004.h"

void FieldHud_EquipMenuCloseOnce(int *p)
{
    if (!p[62]) {
        p[62]=1;
        StageAudio_PlayCue(0, 4, 0, 0, -1);
        QuestTracker_SetRewardParams(G8InteractPrompt_Get(), 0, 0, 0);
        G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 0, 1);
    }
}
