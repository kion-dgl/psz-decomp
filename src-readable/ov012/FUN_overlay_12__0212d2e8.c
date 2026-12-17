// FUN_overlay_12__0212d2e8 - readable. matched: src/ov012/FUN_overlay_12__0212d2e8.c
/* Check whether the player has collected all items in a catalog category. */
#define OV_SELF_0212D2E8
#include "psz_ov012_b.h"

unsigned int CityFacB_Catalog_IsCategoryComplete(void *ctx, int category) {
    int count=ItemCatalog_CountCategory(ctx,category),i=category-1;
    if(count>0 && i>=0 && i<17) {
        unsigned int limit=g_Arm9_ItemCategoryCaps[i];
        if(limit<=OV_U32(count))return 100;
        return (100u*count)/limit;
    }
    return 0;
}
