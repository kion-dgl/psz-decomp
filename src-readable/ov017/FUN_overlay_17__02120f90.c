// FUN_overlay_17__02120f90 - readable. matched: src/ov017/FUN_overlay_17__02120f90.c
/* Return the number of empty item slots remaining in the player's inventory bag. */
#define OV_SELF_02120F90
#include "psz_ov017.h"

int StoryEventMgr_GetBagFreeSlots(void)
{
    char *bag_ptr = OV_CPTR(EquipBag_GetInstance()) + 16;
    int max_slots = OV_S16_AT(bag_ptr, 8);

    return max_slots - ItemBag_CountOccupied(bag_ptr);
}
