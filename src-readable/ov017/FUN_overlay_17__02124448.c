// FUN_overlay_17__02124448 - readable. matched: src/ov017/FUN_overlay_17__02124448.c
/* Script command OpenWindow(animate): open the dialogue box and wait 10 frames. */
#define OV_SELF_02124448
#include "psz_ov017.h"

void StoryCmd_OpenWindow(void *vm)
{
    int animate = OV_BOOL_TEST(StoryScript_PopInt(vm));

    StoryEventMgr_OpenWindow(StoryEventMgr_GetInstance(), animate);
    StoryScript_SetWaitFrames(vm, 10);
}
