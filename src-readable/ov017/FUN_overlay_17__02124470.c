// FUN_overlay_17__02124470 - readable. matched: src/ov017/FUN_overlay_17__02124470.c
/* Script command CloseWindow(animate): close the dialogue box and wait 10 frames. */
#define OV_SELF_02124470
#include "psz_ov017.h"

void StoryCmd_CloseWindow(void *vm)
{
    int animate = OV_BOOL_TEST(StoryScript_PopInt(vm));

    StoryEventMgr_CloseWindow(StoryEventMgr_GetInstance(), animate);
    StoryScript_SetWaitFrames(vm, 10);
}
