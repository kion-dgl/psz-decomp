// FUN_overlay_12__02134274 - readable. matched: src/ov012/FUN_overlay_12__02134274.c
/* Roll randomized and fixed shop stock entries based on character level and policy tables. */
#define OV_SELF_02134274
#include "psz_ov012_c.h"

int CityFacC_ShopStock_GenerateStock(unsigned *self)
{
    int cur_success, cur_level, cur_index;
    const PolicyTable *tbl;
    const Policy *policy;
    int cur_total, *cur_permutation, cur_sample, cur_fixed;
    char *cur_output;
    if (!self[5] || !self[6]) return 0;
    self[7] = (unsigned)RangeState_Create(g_LootOverrideExtra, 0);
    if (!self[7]) return 0;
    g_StageRngOverride = OV_VPTR(self[7]);
    g_LootOverrideActive = 1;
    g_LootOverrideMode = 8;
    g_LootOverrideRegion = 0;
    cur_success = 0;
    cur_level = (OV_U8PTR(SaveMgr_GetActiveRecord(EquipBag_GetInstance())))[86];
    if ((unsigned)cur_level > 100) cur_level = 100;
    tbl = (const PolicyTable *)self[6];
    for (cur_index = 0; cur_index < 10; cur_index++)
        if (cur_level <= tbl->thresholds[cur_index]) goto found; /* note: measured branch layout */
    cur_index = 0;
found: /* note: measured branch layout */
    policy = &tbl->policies[cur_index];
    cur_total = policy->total;
    cur_permutation = 0;
    cur_sample = policy->sample;
    if (cur_sample > 0) {
        cur_permutation = OV012C_S32PTR(psz_new_array((unsigned)cur_total * 4));
        if (cur_permutation) {
            int idx;
            for (idx = 0; idx < cur_total; idx++) cur_permutation[idx] = idx;
            for (idx = 0; idx < cur_sample; idx++) {
                int other = idx + math_rand32((RandCtx *)self[7], (unsigned)(cur_total - idx));
                int *pa = &cur_permutation[idx];
                int *pb = &cur_permutation[other];
                int scratch_val = *pa;
                *pa = *pb;
                *pb = scratch_val;
            }
        } else
            cur_sample = 0;
    }
    cur_fixed = policy->fixed;
    cur_output = OV_CPTR(psz_new_array((unsigned)(cur_fixed + cur_sample) * 20));
    if (cur_output) {
        char *cursor = cur_output;
        int count = 0;
        int idx;
        for (idx = 0; idx < cur_fixed; idx++) {
            CityFacC_ShopStock_ClearEntry(cursor);
            CityFacC_ShopStock_RollItemMods(self, cursor, policy->keys + 4 * idx);
            cursor += 20;
            count++;
        }
        for (idx = 0; idx < cur_sample; idx++) {
            CityFacC_ShopStock_ClearEntry(cursor);
            CityFacC_ShopStock_RollItemMods(self, cursor, policy->keys + 4 * (cur_fixed + cur_permutation[idx]));
            cursor += 20;
            count++;
        }
        self[2] = count;
        self[3] = (unsigned)cur_output;
        cur_success = 1;
    }
    if (cur_permutation) psz_delete_buf(cur_permutation);
    g_StageRngOverride = 0;
    g_LootOverrideActive = 0;
    return cur_success;
}
