// FUN_overlay_12__02128df4 - readable. matched: src/ov012/FUN_overlay_12__02128df4.c
/* Release the auxiliary Storage UI sprite handle if loaded. */
#define OV_SELF_02128DF4
#include "psz_ov012_b.h"

void CityFacB_StorageRes_ReleaseExtraGfx(unsigned int *ctx) {
    if(ctx[4]!=~0U)G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),ctx+4);
}
