// FUN_overlay_12__02130324 - readable. matched: src/ov012/FUN_overlay_12__02130324.c
/* Return from item list to category list, or fade out to exit the item catalog. */
#define OV_SELF_02130324
#include "psz_ov012_c.h"

int CityFacC_ItemCatalog_OnCancel(int *obj)
{
    if (obj[16] != 1) return 0;
    if (obj[17] == 1) {
        CityFacC_FacTask_StartFadeOut(obj, CityFacC_ItemCatalog_GetBackFadeChannel(obj));
        return 1;
    } else {
        obj[16] = 4;
        CityFacC_FacTask_StartFadeOut(obj, 1);
        return 1;
    }
}
