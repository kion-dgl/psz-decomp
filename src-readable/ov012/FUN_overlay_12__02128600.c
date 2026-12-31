// FUN_overlay_12__02128600 - readable. matched: src/ov012/FUN_overlay_12__02128600.c
/* Populate the item-list view with depositable or withdrawable items. */
#define OV_SELF_02128600
#include "psz_ov012_b.h"

#pragma always_inline on

static inline char *get_inv(void)
{
    return EquipBag_GetInstance() + 16;
}

void CityFacB_StorageItemPanel_RebuildList(int *self)
{
    CityFac_ItemList_Clear();
    if (self[1] == 0) {
        int full, count, oldcount, amount, i;
        char *storage, *player, *inventory;
        inventory = get_inv();
        if (self[2] == 0) storage = EquipBag_GetInstance() + 40;
        else storage = EquipBag_GetInstance() + 28;
        player = EquipBag_GetInstance();
        full = 0;
        oldcount = *OV_S16PTR((storage + 8));
        if (oldcount == ItemBag_CountOccupied(storage)) full = 1;
        count = *OV_S16PTR((inventory + 8));
        for (i = 0; i < count; i++) {
            void *item = G8ActionMgr_LookupEntry(inventory, i);
            if (!EquipItem_IsEmpty(item)) {
                int needs = 0;
                int status;
                Config config;
                amount = BagInventory_CalcAddRoom(storage, item, 1, &needs);
                status = 1;
                if (amount == 0) status = 0;
                else if (amount < 0) { amount = -1; status = -1; }
                else if (full && needs) { amount = 0; status = 0; }
                FbMem_ZeroBytes(&config, 24);
                config.words[0] = i;
                config.words[1] = (i >= 0 && i < *OV_S16PTR((player + 12))) ? OV_BOOL_TEST((*OV012B_VPPPTR((player + 8)))[i] != 0) : 0;
                config.words[3] = status;
                config.words[4] = status;
                config.words[2] = amount;
                CityFac_ItemList_AddEntry(item, &config);
            }
        }
    } else {
        int full, count, oldcount, i;
        char *inventory, *storage;
        inventory = EquipBag_GetInstance() + 16;
        if (self[2] == 0) storage = EquipBag_GetInstance() + 40;
        else storage = EquipBag_GetInstance() + 28;
        full = 0;
        oldcount = *OV_S16PTR((inventory + 8));
        if (oldcount == ItemBag_CountOccupied(inventory)) full = 1;
        count = *OV_S16PTR((storage + 8));
        for (i = 0; i < count; i++) {
            void *item = G8ActionMgr_LookupEntry(storage, i);
            if (!EquipItem_IsEmpty(item)) {
                int needs = 0;
                int amount = BagInventory_CalcAddRoom(inventory, item, 0, &needs);
                int status = 1;
                Config config;
                if (amount == 0) status = 0;
                else if (amount < 0) { amount = -1; status = -1; }
                else if (full && needs) { amount = 0; status = 0; }
                FbMem_ZeroBytes(&config, 24);
                config.words[3] = status;
                config.words[4] = status;
                config.words[0] = i;
                config.words[2] = amount;
                CityFac_ItemList_AddEntry(item, &config);
            }
        }
    }
}
