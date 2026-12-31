// FUN_overlay_12__0212cb74 - readable. matched: src/ov012/FUN_overlay_12__0212cb74.c
/* Destroy the Collector/Catalog manager and free its heap allocation. */
#define OV_SELF_0212CB74
#include "psz_ov012_b.h"

void *CityFacB_CatalogMgr_Delete(char *obj) {
    char *ptr;
    *OV012B_VPPTR(obj) = g_CityFacB_CatalogMgrVtbl;
    TaskList_DestroyAll(obj);
    ptr = PlayRecord_GetActive() + 604;
    *OV_S32PTR((ptr + 720)) = 0;
    QuestBanner_DestroyGlobal();
    CityFac_GfxBank_Destroy();
    CityFacB_TextMgr_Destroy();
    CityFacB_BgMgr_Destroy();
    CityFacB_CatalogHw_ResetLayer05();
    if (g_CityFacB_CatalogMgrPtr == obj) g_CityFacB_CatalogMgrPtr = 0;
    TextTable_Dtor(obj + 236);
    TaskMgrBase_Dtor(obj);
    psz_free_secondary(obj);
    return obj;
}
