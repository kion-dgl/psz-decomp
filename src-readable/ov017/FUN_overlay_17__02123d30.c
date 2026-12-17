// FUN_overlay_17__02123d30 - readable. matched: src/ov017/FUN_overlay_17__02123d30.c
/* Resume StoryScriptVm execution from one byte before its saved cursor and update its paused flag. */
#define OV_SELF_02123D30
#include "psz_ov017.h"

int StoryScript_Resume(char *vm)
{
    int finished = StoryScript_RunFromCursor(vm, OV17_CPTR_AT(vm, 40216) - 1);

    OV_S32_AT(vm, 40232) = (finished == 0);
    return finished;
}
