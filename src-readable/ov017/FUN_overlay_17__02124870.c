// FUN_overlay_17__02124870 - readable. matched: src/ov017/FUN_overlay_17__02124870.c
/* Script command ChangeBackground(bg_id): crossfade to a new background and wait 10 frames. */
#define OV_SELF_02124870
#include "psz_ov017.h"

void StoryCmd_ChangeBackground(void *vm)
{
    unsigned int bg_id = StoryScript_PopInt(vm);

    StoryEventMgr_SetBackground(StoryEventMgr_GetInstance(), bg_id, 2);
    StoryScript_SetWaitFrames(vm, 10);
}
