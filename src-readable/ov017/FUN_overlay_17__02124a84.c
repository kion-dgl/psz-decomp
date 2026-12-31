// FUN_overlay_17__02124a84 - readable. matched: src/ov017/FUN_overlay_17__02124a84.c
/* Script command PlayThunder(dir): trigger the thunder visual effect and wait 15 frames. */
#define OV_SELF_02124A84
#include "psz_ov017.h"

void StoryCmd_PlayThunder(void *vm)
{
    unsigned int dir_mode = StoryScript_PopInt(vm);

    StoryEventMgr_PlayThunder(StoryEventMgr_GetInstance(), dir_mode);
    StoryScript_SetWaitFrames(vm, 15);
}
