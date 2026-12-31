// FUN_overlay_12__0212dd00 - readable. matched: src/ov012/FUN_overlay_12__0212dd00.c
/* Tear down the Collector hub menu, clear text, and release its singleton. */
#define OV_SELF_0212DD00
#include "psz_ov012_b.h"

void * CityFacB_CatalogHub_Dtor(int *self) {
    self[0]=OV012B_SYM_U32(g_CityFacB_CatalogHubVtbl);
    TaskList_DestroyAll(self);
    CityFacB_TextMgr_ClearMain();
    self[26]=0;
    CityFacB_CatalogHub_ReleaseMenuGfx(self);
    if(*OV012B_S32PPTR(g_CityFacB_CatalogHubPtr)==self)*OV012B_S32PPTR(g_CityFacB_CatalogHubPtr)=0;
    CityFac_Task_Dtor(self);
    return self;
}
