// FUN_overlay_12__0213233c - readable. matched: src/ov012/FUN_overlay_12__0213233c.c
/* Return whether the player has already learned the technique disc at or above the given level. */
#define OV_SELF_0213233C
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

int CityFacC_ShopItem_IsTechLearned(unsigned char *key, int level)
{
    int cur_ok = OV_BOOL_TEST(key[0] == 3);
    if (cur_ok) {
        if (CombatItem_HasSubCategory(key, 1)) {
            Sub *sub = (Sub *)(SaveMgr_GetActiveRecord(EquipBag_GetInstance()) + 44);
            int index = key[2];
            if (index >= 0 && index <= 10) {
                int learned = sub->learned[index];
                if ((level <= 0 && learned > 0) || level <= learned)
                    return 1;
                return 0;
            }
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
