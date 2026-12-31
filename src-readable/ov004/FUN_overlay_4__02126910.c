// FUN_overlay_4__02126910 - readable. matched: src/ov004/FUN_overlay_4__02126910.c
/* Return to the parent menu on B press and set the exit state flag. */
#define OV_SELF_02126910
#include "psz_ov004.h"

void FieldHud_ItemMenuCheckCancelBack(int *p)
{
    if (Pad_IsRepeatPressed(2)) {
        StageAudio_PlayCue(0, 1, 0, 0, -1);
        G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 1, 1);
        p[47]|=16;
    }
}
