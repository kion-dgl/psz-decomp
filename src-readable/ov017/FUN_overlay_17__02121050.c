// FUN_overlay_17__02121050 - readable. matched: src/ov017/FUN_overlay_17__02121050.c
/* Construct an event reward item from the DNR reward table and grant it to the player's bag. */
#define OV_SELF_02121050
#include "psz_ov017.h"

int StoryEventMgr_GiveRewardItem(void *mgr, int table_idx, int entry_idx)
{
    int file_size, granted, slot_count;
    unsigned int item_words[4];
    StoryRewardRow *row_ptr;
    void *list_buf;

    if (table_idx < 0 || table_idx >= 4)
        return 0;
    if (entry_idx < 0)
        return 0;
    file_size = 0;
    list_buf = File_LoadSync(g_StoryEvent_RewardListPaths[table_idx], &file_size, 16);
    if (!list_buf)
        return 0;
    granted = 1;
    row_ptr = &OV_PTR(StoryRewardRow *, Rel_ResolveTable(list_buf))[entry_idx];
    BattleItemEntry_Clear(item_words);
    OV_U8PTR(item_words)[0] = row_ptr->cols[0];
    OV_U8PTR(item_words)[3] = row_ptr->cols[1];
    OV_U8PTR(item_words)[1] = row_ptr->cols[2];
    OV_U8PTR(item_words)[2] = row_ptr->cols[3];
    switch (row_ptr->cols[0]) {
    case 0:
        G10_ItemSetWeaponAttr(item_words, 1, row_ptr->cols[4]);
        G10_ItemSetWeaponAttr(item_words, 2, row_ptr->cols[5]);
        G10_ItemSetWeaponAttr(item_words, 3, row_ptr->cols[6]);
        G10_ItemSetWeaponAttr(item_words, 4, row_ptr->cols[7]);
        G10_ItemSetWeaponAttr(item_words, 5, row_ptr->cols[8]);
        item_words[2] = (item_words[2] & 0xfffc1fff) | (OV_U32(row_ptr->cols[9]) << 13);
        item_words[2] = (item_words[2] & 0xfffff1ff) | (OV_U32(row_ptr->cols[10]) << 9);
        item_words[1] = (item_words[1] & ~15u) | (row_ptr->cols[11] & 15);
        break;
    case 1:
        G10_ItemSetArmorAttr(item_words, 1, row_ptr->cols[4]);
        G10_ItemSetArmorAttr(item_words, 2, row_ptr->cols[5]);
        G10_ItemSetArmorAttr(item_words, 3, row_ptr->cols[6]);
        G10_ItemSetArmorAttr(item_words, 4, row_ptr->cols[7]);
        G10_ItemSetArmorAttr(item_words, 5, row_ptr->cols[8]);
        slot_count = row_ptr->cols[9];
        if (slot_count > 4)
            slot_count = 4;
        item_words[1] = (item_words[1] & 0xfe3fffff) | (OV_U32(slot_count) << 22);
        break;
    case 2:
        break;
    case 3:
        G10_ItemSetStackCount(item_words, row_ptr->cols[4]);
        break;
    default:
        granted = 0;
        break;
    }
    if (granted == 1)
        G8Inventory_AddItem(OV_CPTR(EquipBag_GetInstance()) + 16, item_words, 0);
    if (list_buf)
        psz_delete_array(list_buf);
    return granted;
}
