// FUN_overlay_17__02123d6c - readable. matched: src/ov017/FUN_overlay_17__02123d6c.c
/* Increment or decrement the StoryScriptVm pause-lock reference count, clamping at zero. */
#define OV_SELF_02123D6C
#include "psz_ov017.h"

void StoryScript_AdjustPauseLock(StoryScriptPauseView *vm, int lock_action)
{
    if (lock_action == 1)
        vm->pause_lock++;
    else
        vm->pause_lock--;
    vm->pause_lock = (vm->pause_lock < 0) ? 0 : vm->pause_lock;
}
