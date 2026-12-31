// FUN_overlay_12__0212cbe4 - readable. matched: src/ov012/FUN_overlay_12__0212cbe4.c
/* Return the static 66-entry enemy catalog table and its count. */
#define OV_SELF_0212CBE4
#include "psz_ov012_b.h"

void *CityFacB_Catalog_GetEnemyTable(unsigned int *count) {
    *count=66;
    return OV012B_SYM_VPTR(g_CityFacB_EnemyCatalogTable);
}
