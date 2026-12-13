// FUN_overlay_17__021248b4 - readable. matched: src/ov017/FUN_overlay_17__021248b4.c
/* Script command ScrollEventPicture(axis, delta, frames): scroll the event CG and wait frames + 1. */
#define OV_SELF_021248B4
#include "psz_ov017.h"

void StoryCmd_ScrollEventPicture(void *vm)
{
    int frames = StoryScript_PopInt(vm);
    int delta = StoryScript_PopInt(vm);
    int axis = StoryScript_PopInt(vm);

    StoryEventMgr_ScrollEventPicture(StoryEventMgr_GetInstance(), axis, delta, frames);
    StoryScript_SetWaitFrames(vm, frames + 1);
}
