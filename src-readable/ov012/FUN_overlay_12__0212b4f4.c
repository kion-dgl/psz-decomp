// FUN_overlay_12__0212b4f4 - readable. matched: src/ov012/FUN_overlay_12__0212b4f4.c
/* Restore the player's inventory, equipped slots, and Meseta from backup. */
#define OV_SELF_0212B4F4
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_RestoreBackupInv(int *self)
{
    if (self[0x89]) {
        if (self[0x7e]) {
            char *inv = EquipBag_GetInstance() + 16;
            char *mgr = EquipBag_GetInstance();
            int i, count_cur, cap;

            G8SlotTable_Prepare(mgr);
            G8ActionMgr_Commit(mgr);
            EquipBag_UnequipMag(mgr);
            for (i = 0; i < 4; i++)
                EquipBag_UnequipUnitSlot(mgr, OV_U8(i));
            count_cur = ItemBag_CountOccupied(inv);
            for (i = 0; i < count_cur; i++)
                Inventory_SetSlotCountV3(inv, i, -1);
            cap = self[0x87];
            if (*OV_S16PTR((inv + 8)) >= cap)
                crt_memcpy(ItemBag_GetSlot(inv, 0), OV_CVPTR(self[0x7e]), cap << 4);
            SlotTable_ActivateEntry(mgr, self[0x7f]);
            G8ActionMgr_RecordPrimary(mgr, self[0x80]);
            EquipBag_EquipMag(mgr, self[0x81]);
            for (i = 0; i < 4; i++)
                G8ActionMgr_RecordEquip(mgr, self[0x82 + i], OV_U8(i));
        }
        *OV_S32PTR((SaveMgr_GetActiveRecord(EquipBag_GetInstance()) + 52)) = self[0x88];
    }
}
