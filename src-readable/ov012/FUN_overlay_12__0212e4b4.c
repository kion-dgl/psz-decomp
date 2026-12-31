// FUN_overlay_12__0212e4b4 - readable. matched: src/ov012/FUN_overlay_12__0212e4b4.c
/* Begin closing the Item Collection sub-view on cancel. */
#define OV_SELF_0212E4B4
#include "psz_ov012_b.h"

int CityFacB_ItemCatalog_OnCancel(unsigned int *ctx) {
    if(ctx[16]!=1)return 0;
    ctx[16]=2;
    CityFac_Task_RequestClose(ctx,1);
    return 1;
}
