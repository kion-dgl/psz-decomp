// FUN_overlay_12__02134020 - readable. matched: src/ov012/FUN_overlay_12__02134020.c
/* Return whether the local player can equip or use the given item via the info window. */
#define OV_SELF_02134020
#include "psz_ov012_c.h"

int CityFacC_ShopInfoWin_CanEquipItem(void *item)
{
    if (CityFacC_ShopInfoWin_IsReady()) {
        int allowed = ItemEquip_IsAllowedForActor(ItemInfoWin_GetInstance(), item);
        if (allowed && CombatItem_HasCategory(item, 3) && CombatItem_HasSubCategory(item, 1)) {
            unsigned char *state = g_CityFacC_ShopInfoWinInst;
            void *record = *OV012C_VPPTR((state + 336));
            if (record)
                return TechDisk_CanLearn(record, item);
        }
        return allowed;
    }
    return 0;
}
