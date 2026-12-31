// FUN_overlay_12__02128dc0 - readable. matched: src/ov012/FUN_overlay_12__02128dc0.c
/* Release the two primary Storage UI sprite handles if loaded. */
#define OV_SELF_02128DC0
#include "psz_ov012_b.h"

void CityFacB_StorageRes_ReleasePrimaryGfx(int *ctx) {
    if(ctx[2]!=-1)G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),ctx+2);
    if(ctx[3]!=-1)G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),ctx+3);
}
