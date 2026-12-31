// FUN_overlay_12__0212d700 - readable. matched: src/ov012/FUN_overlay_12__0212d700.c
/* Set the visibility flag on the global overlay indicator widget if present. */
#define OV_SELF_0212D700
#include "psz_ov012_b.h"

unsigned int CityFacB_CatalogUi_SetOverlayIndicator(unsigned int value) {
    unsigned int *object=g_CityFacB_OverlayIndicatorPtr;
    if(object) object[16]=value;
    return value;
}
