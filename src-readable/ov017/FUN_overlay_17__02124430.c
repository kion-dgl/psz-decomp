// FUN_overlay_17__02124430 - readable. matched: src/ov017/FUN_overlay_17__02124430.c
/* Script command GetSelect(): push the player's last chosen dialogue menu option index. */
#define OV_SELF_02124430
#include "psz_ov017.h"

void StoryCmd_GetSelect(void *vm)
{
    int choice_idx = StoryEventMgr_GetSelectResult(StoryEventMgr_GetInstance());

    StoryScript_PushInt(vm, choice_idx);
}
