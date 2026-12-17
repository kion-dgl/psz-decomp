// FUN_overlay_12__0212f424 - readable. matched: src/ov012/FUN_overlay_12__0212f424.c
/* Toggle between Bestiary 2D list mode and 3D model preview mode. */
#define OV_SELF_0212F424
#include "psz_ov012_b.h"

int CityFacB_Bestiary_OnConfirm(int *ctx) {
    if(ctx[16]!=4)return 0;
    if(ctx[18]>0) {
        CityFac_Task_RequestClose(ctx,0);
        ctx[16]=ctx[17]==0?5:6;
        return 1;
    }
    return 0;
}
