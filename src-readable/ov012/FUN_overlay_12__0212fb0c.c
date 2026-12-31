// FUN_overlay_12__0212fb0c - readable. matched: src/ov012/FUN_overlay_12__0212fb0c.c
/* Populate the discovered item key list for the selected category and enter item browse mode. */
#define OV_SELF_0212FB0C
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_EnterItemList(int *self)
{
    char *cur_tbl = PlayRecord_GetActive() + 36;
    int cur_cat = self[37] + 1;
    self[19] = ItemCatalog_CountCategory(cur_tbl, cur_cat);
    CityFacC_ScrollList_Init(self + 42, self[19], 5, 0);
    self[17] = 1;
    self[47] = 1;
    if (self[39]) {
        psz_delete_buf(OV_VPTR(self[39]));
        self[39] = 0;
    }
    self[39] = (int)psz_new_array(self[19] << 2);
    if (self[39]) {
        unsigned char key[4];
        int count = 0;
        FbMem_ZeroBytes(key, 4);
        key[1] = cur_cat;
        if (self[37] == 16) {
            int group_val;
            for (group_val = 0; group_val < 64 && group_val < 33 && count < self[19]; group_val++) {
                key[3] = group_val;
                if (CityFacC_ItemCatalog_HasDiscoveredKey(cur_tbl, key)) {
                    ItemIdKey_Copy(OV_VPTR((self[39] + (count << 2))), key);
                    count++;
                }
            }
        } else {
            int sub, idx;
            for (sub = 0; sub < 4; sub++) {
                key[3] = sub;
                for (idx = 0; idx < 24 && count < self[19]; idx++) {
                    key[2] = idx;
                    if (CityFacC_ItemCatalog_HasDiscoveredKey(cur_tbl, key)) {
                        ItemIdKey_Copy(OV_VPTR((self[39] + (count << 2))), key);
                        count++;
                    }
                }
            }
        }
    }
}
