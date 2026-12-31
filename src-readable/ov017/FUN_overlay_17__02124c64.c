// FUN_overlay_17__02124c64 - readable. matched: src/ov017/FUN_overlay_17__02124c64.c
/* Script command CheckItemEmpty(): push the number of empty slots in the player's inventory bag. */
#define OV_SELF_02124C64
#include "psz_ov017.h"

void StoryCmd_CheckItemEmpty(void *vm)
{
    int free_slots;

    StoryEventMgr_GetInstance();
    free_slots = StoryEventMgr_GetBagFreeSlots();
    StoryScript_PushInt(vm, free_slots);
}
