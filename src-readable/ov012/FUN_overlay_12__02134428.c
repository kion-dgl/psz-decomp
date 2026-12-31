// FUN_overlay_12__02134428 - readable. matched: src/ov012/FUN_overlay_12__02134428.c
/* Populate an item stock entry with extra modifiers, element adjustments, and calculated price. */
#define OV_SELF_02134428
#include "psz_ov012_c.h"

void CityFacC_ShopStock_RollItemMods(unsigned *self, Item *item, const unsigned char *id)
{
    item->price = 0;
    item->id[0] = id[0]; item->id[1] = id[1]; item->id[2] = id[2]; item->id[3] = id[3];
    ItemDesc_ApplyExtraMod(item, 0);
    if ((self[1] == 4) ? E1 : E0) {
        unsigned *catalog = OV012C_U32PTR(self[6]);
        Price *prices = (Price *)catalog[40];
        if (prices) {
            int count = (int)catalog[41];
            unsigned key = G8ItemKey_Hash(id);
            int idx;
            for (idx = 0; idx < count; idx++) {
                if (key == G8ItemKey_Hash(prices + idx)) {
                    item->price = prices[idx].price;
                    break;
                }
            }
        }
    } else {
        void *group = CityFacC_ShopStock_FindPriceCategory(self, id);
        int *entry = CityFacC_ShopStock_FindPriceEntry(group, id);
        item->price = CityFacC_ShopStock_ApplyPriceModifiers(item, *entry);
    }
}
