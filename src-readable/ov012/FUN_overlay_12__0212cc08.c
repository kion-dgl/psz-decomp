// FUN_overlay_12__0212cc08 - readable. matched: src/ov012/FUN_overlay_12__0212cc08.c
/* Step the Collector manager across title-unlock check, popup, and hub menu. */
#define OV_SELF_0212CC08
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacB_CatalogMgr_Update(Obj_cc08 *self) {
    switch (self->state) {
    case 0:
        if (OV012B_EBOOL_NZ(self->ready)) {
            if (CityFacB_CatalogMgr_ScanNewUnlocks(self))
                self->state = 2;
            else {
                CityFacB_CatalogHub_Create(self, 0);
                self->state = 1;
            }
        }
        break;
    case 2:
        if (!CityFac_Task_FindChildById(self->handle, self)) {
            self->handle = -1;
            CityFacB_CatalogHub_Create(self, 1);
            self->state = 1;
        }
        break;
    case 1:
        if (OV012B_EBOOL_Z(g_CityFacB_CatalogHubPtr)) {
            self->state = 3;
            self->v2();
        }
        break;
    }
}

#ifdef __cplusplus
}
#endif
