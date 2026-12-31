// FUN_overlay_12__02132254 - readable. matched: src/ov012/FUN_overlay_12__02132254.c
/* Check whether the active character meets class, race, and level requirements for an item. */
#define OV_SELF_02132254
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

int CityFacC_ShopItem_CheckEquipReq(unsigned char *key)
{
    unsigned char *player = SaveMgr_GetActiveRecord(EquipBag_GetInstance());
    int cur_category = *OV012C_S8PTR((player + 33));
    int cur_type = *OV012C_S8PTR((player + 32));
    int cur_job = *OV012C_S8PTR((player + 34));
    int cur_level = player[86];
    switch (key[0]) {
    case 0: {
        unsigned char *meta;
        if (CombatItem_HasSubCategory(key, 17)) break;
        meta = CombatItemDB_GetWeaponGrindRec(key);
        if (meta) {
            int ok = 0;
            if (OV_BOOL_TEST(meta[7] <= cur_level)) {
                if ((((*OV_REG_U32_PTR(meta)>> 18) & (1u << cur_category)) ? 1 : 0)) {
                    unsigned int bits = *OV_REG_U32_PTR(meta);
                    if ((((bits >> 20) & (1u << G9Char_ResolveClassIndex(cur_type, cur_job))) ? 1 : 0))
                        ok = 1;
                }
            }
            return ok;
        }
        return 0;
    }
    case 1: {
        unsigned char *meta = CombatItemDB_GetArmorGrindRec(key);
        if (meta) {
            int ok = 0;
            if (OV_BOOL_TEST(meta[13] <= cur_level)) {
                if (((*(OvVu16 *)(meta + 14) & (1u << cur_category)) ? 1 : 0)) {
                    unsigned int bits = *(OvVu16 *)(meta + 14);
                    if ((((bits >> 2) & (1u << G9Char_ResolveClassIndex(cur_type, cur_job))) ? 1 : 0))
                        ok = 1;
                }
            }
            return ok;
        }
        return 0;
    }
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
