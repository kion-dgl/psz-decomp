// FUN_overlay_12__0212cbfc - readable. matched: src/ov012/FUN_overlay_12__0212cbfc.c
/* Return the static 100-entry title reward table and its count. */
#define OV_SELF_0212CBFC
#include "psz_ov012_b.h"

void *CityFacB_Catalog_GetRewardTable(unsigned int *count) {
    *count=100;
    return OV012B_SYM_VPTR(g_CityFacB_TitleRewardTable);
}
