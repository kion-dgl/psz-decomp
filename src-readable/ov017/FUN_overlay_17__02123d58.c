// FUN_overlay_17__02123d58 - readable. matched: src/ov017/FUN_overlay_17__02123d58.c
/* Raise the StoryScriptVm wait countdown to at least min_frames frames. */
#define OV_SELF_02123D58
#include "psz_ov017.h"

void StoryScript_SetWaitFrames(char *vm, int min_frames)
{
    int cur_wait = OV17_S32_OFF(vm, 0x9d20);

    if (cur_wait <= min_frames)
        cur_wait = min_frames;
    OV17_S32_OFF(vm, 0x9d20) = cur_wait;
}
