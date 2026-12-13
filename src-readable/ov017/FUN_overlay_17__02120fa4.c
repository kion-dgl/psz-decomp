// FUN_overlay_17__02120fa4 - readable. matched: src/ov017/FUN_overlay_17__02120fa4.c
/* Check whether the event reward item at (table_idx, entry_idx) can fit in the player's bag. */
#define OV_SELF_02120FA4
#include "psz_ov017.h"

int StoryEventMgr_CanAddRewardItem(void *mgr, int table_idx, int entry_idx)
{
    StoryRewardCheckFrame work;
    void *list_buf = 0;
    StoryRewardRow *row_ptr;
    char *bag_ptr;
    int can_add;

    if (table_idx < 0 || table_idx >= 4)
        return 0;
    if (entry_idx < 0)
        return 0;
    work.file_size = 0;
    list_buf = File_LoadSync(g_StoryEvent_RewardListPaths[table_idx], &work.file_size, 16);
    if (!list_buf)
        return 0;
    row_ptr = OV_PTR(StoryRewardRow *, Rel_ResolveTable(list_buf)) + entry_idx;
    BattleItemEntry_Clear(work.item);
    work.item[0] = row_ptr->cols[0];
    work.item[3] = row_ptr->cols[1];
    work.item[1] = row_ptr->cols[2];
    work.item[2] = row_ptr->cols[3];
    if (row_ptr->cols[0] == 3)
        G10_ItemSetStackCount(work.item, row_ptr->cols[4]);
    bag_ptr = OV_CPTR(EquipBag_GetInstance()) + 16;
    work.needs_new_slot = 0;
    can_add = BagInventory_CalcAddRoom(bag_ptr, work.item, 0, &work.needs_new_slot);
    if (work.needs_new_slot == 1) {
        int max_slots = OV_S16_AT(bag_ptr, 8);

        if (max_slots - ItemBag_CountOccupied(bag_ptr) <= 0)
            can_add = 0;
    }
    if (list_buf)
        psz_delete_array(list_buf);
    return can_add;
}
