// FUN_overlay_12__0212df90 - readable. matched: src/ov012/FUN_overlay_12__0212df90.c
/* Restore the Collector hub menu when a child sub-view finishes. */
#define OV_SELF_0212DF90
#include "psz_ov012_b.h"

void CityFacB_CatalogHub_OnSubViewClosed(unsigned int *ctx) {
    if(ctx[16]==2) {
        CityFacB_CatalogHub_SetupScreen(ctx);
        ctx[16]=1;
        ctx[28]=~0U;
    }
}
