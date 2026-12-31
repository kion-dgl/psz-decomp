// FUN_overlay_17__02124498 - readable. matched: src/ov017/FUN_overlay_17__02124498.c
/* Script command Wait(frames): pause script execution for the popped frame count. */
#define OV_SELF_02124498
#include "psz_ov017.h"

void StoryCmd_Wait(void *vm)
{
    StoryScript_SetWaitFrames(vm, StoryScript_PopInt(vm));
}
