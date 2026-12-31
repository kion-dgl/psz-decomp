// FUN_overlay_12__02131388 - readable. matched: src/ov012/FUN_overlay_12__02131388.c
/* Scan earned but unclaimed class-matching title rewards and refresh the scroll list. */
#define OV_SELF_02131388
#include "psz_ov012_c.h"

void CityFacC_TitleReward_RebuildList(char *ctx)
{
    int cur_count = 0, i;
    void *cur_table = CityFacC_CatalogData_GetRewardTable(&cur_count);
    signed char *player = SaveMgr_GetActiveRecord(EquipBag_GetInstance());
    char *cur_flags;
    *OV012C_S32PTR((ctx + 68))= 0;
    cur_flags = PlayRecord_GetActive();
    for (i = 0; i < 100 && i < cur_count; i++) {
        signed char *entry = CityFacC_RewardTable_GetForClass(cur_table, player[33], player[32], player[34]);
        if (entry && ((entry[4] >= 0) ? E1 : E0) && TitleFlag_IsSet(i, cur_flags + 10) && !TitleFlag_IsSet(i, cur_flags + 23)) {
            *OV012C_S32PTR((ctx + 72 + 4 * (*OV012C_S32PTR((ctx + 68)))))= i;
            ++*OV012C_S32PTR((ctx + 68));
        }
    }
    {
        int num_items = *OV012C_S32PTR((ctx + 68));
        *OV012C_VOL_PTR(int, (ctx + 484))= *OV012C_S32PTR((ctx + 484));
        *OV012C_S32PTR((ctx + 476))= num_items;
    }
    *OV012C_S32PTR((ctx + 480))= 3;
    CityFacC_ScrollList_ClampSelection(ctx + 476);
    *OV012C_S32PTR((ctx + 492))= 1;
}
