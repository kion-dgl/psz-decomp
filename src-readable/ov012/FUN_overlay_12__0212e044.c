// FUN_overlay_12__0212e044 - readable. matched: src/ov012/FUN_overlay_12__0212e044.c
/* Flag the Collector hub to restore 2D VRAM after leaving the 3D Bestiary. */
#define OV_SELF_0212E044
#include "psz_ov012_b.h"

unsigned int CityFacB_CatalogHub_MarkNeedsVramReset(void) {
    unsigned int *object=*OV012B_U32PPTR(OV012B_SYM_U32(g_CityFacB_CatalogHubPtr));
    if(object) {
        object[27]=1;
        return 1;
    }
    return OV012B_SYM_U32(g_CityFacB_CatalogHubPtr);
}
