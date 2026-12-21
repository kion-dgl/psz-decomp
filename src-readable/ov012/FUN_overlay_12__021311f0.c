// FUN_overlay_12__021311f0 - readable. matched: src/ov012/FUN_overlay_12__021311f0.c
/* Check whether the given title identifier appears in the unlocked title info array. */
#define OV_SELF_021311F0
#include "psz_ov012_c.h"

int CityFacC_TitleList_HasUnlockedId(void *unused_ctx, int value)
{
    unsigned char *ptr = CityFacC_CatalogData_GetTitleInfo();
    if (ptr) {
        int num_items = *OV012C_S32PTR((ptr + 192)), i;
        for (i = 0; i < num_items; i++)
            if ((unsigned char)value == ptr[81 + i]) return 1;
    }
    return 0;
}
