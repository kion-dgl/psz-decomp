// FUN_overlay_12__0213302c - readable. matched: src/ov012/FUN_overlay_12__0213302c.c
/* Insert an item and its auxiliary metadata into a tab buffer in sorted sort-key order. */
#define OV_SELF_0213302C
#include "psz_ov012_c.h"

void CityFacC_ShopList_InsertSorted(char *self, const void *item, const void *aux)
{
    if (*OV012C_S32PTR((self + 4000))< 100) {
        int ins = -1;
        int idx;
        for (idx = 0; idx < *OV012C_S32PTR((self + 4000)); idx++) {
            unsigned int k_existing = CityFacC_ShopList_CalcSortKey(self, self + idx * 0x28);
            unsigned int k_new = CityFacC_ShopList_CalcSortKey(self, item);
            if (k_existing > k_new) {
                ins = idx;
                break;
            }
            if (k_existing == k_new && CityFacC_ShopList_CompareTechLevel(self, self + idx * 0x28, item)) {
                ins = idx;
                break;
            }
        }
        if (ins >= 0) {
            for (idx = *OV012C_S32PTR((self + 4000)); idx > ins; idx--) {
                char *prev = self + (idx - 1) * 0x28;
                char *curr = self + idx * 0x28;
                BattleItemEntry_Copy(curr, prev);
                CityFacC_ShopList_CopyAuxData(curr + 16, prev + 16);
            }
            BattleItemEntry_Copy(self + ins * 0x28, item);
            CityFacC_ShopList_CopyAuxData(self + ins * 0x28 + 16, aux);
        } else {
            BattleItemEntry_Copy(self + *OV012C_S32PTR((self + 4000))* 0x28, item);
            CityFacC_ShopList_CopyAuxData(self + *OV012C_S32PTR((self + 4000))* 0x28 + 16, aux);
        }
        (*OV012C_S32PTR((self + 4000)))++;
    }
}
