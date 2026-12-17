// FUN_overlay_17__021248e8 - readable. matched: src/ov017/FUN_overlay_17__021248e8.c
/* Script command ChangeEventPicture(pic_id): fade-transition to an event CG and wait 10 frames. */
#define OV_SELF_021248E8
#include "psz_ov017.h"

void StoryCmd_ChangeEventPicture(void *vm)
{
    unsigned int pic_id = StoryScript_PopInt(vm);

    StoryEventMgr_SetEventPicture(StoryEventMgr_GetInstance(), pic_id, 2);
    StoryScript_SetWaitFrames(vm, 10);
}
