// FUN_overlay_17__02124ca4 - readable. matched: src/ov017/FUN_overlay_17__02124ca4.c
/* Script command GiveItem(table, idx): award the indexed event reward item to the player's inventory. */
#define OV_SELF_02124CA4
#include "psz_ov017.h"

int StoryCmd_GiveItem(void *vm)
{
    unsigned int entry_idx = StoryScript_PopInt(vm);
    unsigned int table_idx = StoryScript_PopInt(vm);

    return StoryEventMgr_GiveRewardItem(StoryEventMgr_GetInstance(), table_idx, entry_idx);
}
