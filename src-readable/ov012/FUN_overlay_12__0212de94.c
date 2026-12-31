// FUN_overlay_12__0212de94 - readable. matched: src/ov012/FUN_overlay_12__0212de94.c
/* Begin opening the selected enabled Collector sub-view on confirm. */
#define OV_SELF_0212DE94
#include "psz_ov012_b.h"

int CityFacB_CatalogHub_OnConfirm(int *ctx) {
    int index;
    if(ctx[16]!=1)return 0;
    index=ctx[17];
    if(index>=0&&index<7&&(OV_S32PTR((OV_CPTR(ctx)+ 72)))[index]) {
        ctx[16]=2;
        CityFac_Task_RequestClose(ctx,ctx[17]==2?E0:E1);
        return 1;
    }
    StageAudio_PlayCue(0,5,0,0,-1);
    return 0;
}
