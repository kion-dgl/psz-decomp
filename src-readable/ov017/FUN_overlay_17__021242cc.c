// FUN_overlay_17__021242cc - readable. matched: src/ov017/FUN_overlay_17__021242cc.c
/* Script command Input(): push the current pad repeat mask and wait at least 1 frame. */
#define OV_SELF_021242CC
#include "psz_ov017.h"

void StoryCmd_Input(void *vm)
{
    StoryScript_PushInt(vm, Pad_GetRepeatMask());
    StoryScript_SetWaitFrames(vm, 1);
}
