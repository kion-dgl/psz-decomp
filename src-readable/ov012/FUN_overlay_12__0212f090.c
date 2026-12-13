// FUN_overlay_12__0212f090 - readable. matched: src/ov012/FUN_overlay_12__0212f090.c
/* Mark the Bestiary closing and request VRAM restore if leaving 3D mode. */
#define OV_SELF_0212F090
#include "psz_ov012_b.h"

void CityFacB_Bestiary_BeginExit(int *ctx) {
    ctx[16]=7;
    if(ctx[17]==1) {
        CityFacB_CatalogHub_MarkNeedsVramReset(ctx);
        CityFac_Task_RequestClose(ctx,0);
    } else if(ctx[17]==0)CityFac_Task_RequestClose(ctx,1);
}
