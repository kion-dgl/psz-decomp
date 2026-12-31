// FUN_overlay_12__0212e01c - readable. matched: src/ov012/FUN_overlay_12__0212e01c.c
/* Release the Collector hub's menu button sprite handle if loaded. */
#define OV_SELF_0212E01C
#include "psz_ov012_b.h"

void CityFacB_CatalogHub_ReleaseMenuGfx(int *ctx) {
    if(ctx[25]!=-1) {
        int handle=ctx[25];
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),&handle);
        ctx[25]=-1;
    }
}
