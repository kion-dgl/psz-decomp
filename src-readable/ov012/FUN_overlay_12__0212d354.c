// FUN_overlay_12__0212d354 - readable. matched: src/ov012/FUN_overlay_12__0212d354.c
/* Check whether an item key is marked discovered in the item catalog table. */
#define OV_SELF_0212D354
#include "psz_ov012_b.h"

int CityFacB_Catalog_IsItemDiscovered(const struct Table *table, const unsigned char *key) {
    unsigned int category = OV_U32(key[1]) - 1;
    if (category < 16) return CityFacB_Catalog_TestGridBit(table->grids[category], key);
    if (category == 16) {
        unsigned int bit = key[3];
        unsigned int group = bit >> 3;
        if (group < 8) {
            unsigned char b = table->extra[group];
            unsigned char pkt = OV_U8((1 << (bit & 7)));
            if (b & pkt) return 1;
            return 0;
        }
    }
    return 0;
}
