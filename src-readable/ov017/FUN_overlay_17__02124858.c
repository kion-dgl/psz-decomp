// FUN_overlay_17__02124858 - readable. matched: src/ov017/FUN_overlay_17__02124858.c
/* Script command SetBackground(bg_id): immediately display the specified story background. */
#define OV_SELF_02124858
#include "psz_ov017.h"

void StoryCmd_SetBackground(void *vm)
{
    unsigned int bg_id = StoryScript_PopInt(vm);
    void *mgr = StoryEventMgr_GetInstance();

    StoryEventMgr_SetBackground(mgr, bg_id, 0);
}
