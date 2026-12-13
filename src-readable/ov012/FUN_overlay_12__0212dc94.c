// FUN_overlay_12__0212dc94 - readable. matched: src/ov012/FUN_overlay_12__0212dc94.c
/* Construct the Collector hub menu and copy its seven category enable flags. */
#define OV_SELF_0212DC94
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void *CityFacB_CatalogHub_Ctor(int *self, void *parent, int active) {
    int i;
    CityFac_Task_Ctor(self, parent, 0);
    *OV012B_VPPTR(self) = g_CityFacB_CatalogHubVtbl;
    self[16] = 0;
    self[17] = 0;
    FbMem_ZeroBytes(self + 18, 28);
    self[25] = -1;
    self[26] = 0;
    self[27] = 0;
    self[28] = -1;
    AT1_MI_CpuFillFast(0, self + 18, 28);
    for (i = 0; i < 7; i++) self[18 + i] = g_CityFacB_CatalogHubEnableDefaults[i];
    if (active) CityFac_Task_RequestClose(self, 1);
    else (OV_PTR(Obj_0212dc94 *, self))->v14();
    return self;
}

#ifdef __cplusplus
}
#endif
