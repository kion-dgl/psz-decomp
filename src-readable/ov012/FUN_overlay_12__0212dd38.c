// FUN_overlay_12__0212dd38 - readable. matched: src/ov012/FUN_overlay_12__0212dd38.c
/* Destroy the Collector hub menu and free its heap allocation. */
#define OV_SELF_0212DD38
#include "psz_ov012_b.h"

void * CityFacB_CatalogHub_Delete(int *self) {
    self[0]=OV012B_SYM_U32(g_CityFacB_CatalogHubVtbl);
    TaskList_DestroyAll(self);
    CityFacB_TextMgr_ClearMain();
    self[26]=0;
    CityFacB_CatalogHub_ReleaseMenuGfx(self);
    if(g_CityFacB_CatalogHubPtr.field_0==self)g_CityFacB_CatalogHubPtr.field_0=0;
    CityFac_Task_Dtor(self);
    psz_free_secondary(self);
    return self;
}
