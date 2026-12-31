// FUN_overlay_12__0212dee4 - readable. matched: src/ov012/FUN_overlay_12__0212dee4.c
/* Begin closing the Collector hub menu on cancel. */
#define OV_SELF_0212DEE4
#include "psz_ov012_b.h"

int CityFacB_CatalogHub_OnCancel(unsigned int *ctx) {
    if(ctx[16]!=1)return 0;
    ctx[16]=3;
    CityFac_Task_RequestClose(ctx,1);
    return 1;
}
