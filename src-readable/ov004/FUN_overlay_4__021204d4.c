// FUN_overlay_4__021204d4 - readable. matched: src/ov004/FUN_overlay_4__021204d4.c
/* Trigger the field menu transition when the sub-screen menu touch button is tapped. */
#define OV_SELF_021204D4
#include "psz_ov004.h"

void FieldHud_CoreCheckTouchOpen(void)
{
    int rect[4];
    if (ScreenFade_IsAnyActive())return;
    rect[0]=144;
    rect[1]=107;
    rect[2]=64;
    rect[3]=64;
    if (Touch_HitTestTriggered(rect)&&g_FieldHud_CoreState[8]==0) {
        g_FieldHud_CoreState[8]=1;
        G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 10, 1);
        StageAudio_PlayCue(0, 4, 0, 0, -1);
    }
}
