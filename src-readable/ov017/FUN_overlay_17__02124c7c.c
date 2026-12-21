// FUN_overlay_17__02124c7c - readable. matched: src/ov017/FUN_overlay_17__02124c7c.c
/* Script command CheckCountableItemEmpty(table, idx): push whether a stackable reward item fits in bag. */
#define OV_SELF_02124C7C
#include "psz_ov017.h"

void StoryCmd_CheckCountableItemEmpty(void *vm)
{
    unsigned int entry_idx = StoryScript_PopInt(vm);
    unsigned int table_idx = StoryScript_PopInt(vm);
    unsigned int fits = StoryEventMgr_CanAddRewardItem(StoryEventMgr_GetInstance(), table_idx, entry_idx);

    StoryScript_PushInt(vm, fits);
}
