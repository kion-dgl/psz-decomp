// FUN_overlay_12__0212cbf0 - readable. matched: src/ov012/FUN_overlay_12__0212cbf0.c
/* Return the static 100-entry title display table and its count. */
#define OV_SELF_0212CBF0
#include "psz_ov012_b.h"

void *CityFacB_Catalog_GetTitleTable(unsigned int *count) {
    *count=100;
    return OV012B_SYM_VPTR(g_CityFacB_TitleDisplayTable);
}
