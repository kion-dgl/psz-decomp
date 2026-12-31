// FUN_overlay_12__0212c8bc - readable. matched: src/ov012/FUN_overlay_12__0212c8bc.c
/* Clear the primary text canvas and zero its BG1 screen RAM. */
#define OV_SELF_0212C8BC
#include "psz_ov012_b.h"

int *CityFacB_TextMgr_Dtor(int *ctx) {
    void *screen;
    TextBoxCanvas_ClearSurface(ctx+1,0);
    if(ctx[0])screen=G10_GxSubBg1ScrPtr();
    else screen=G10_GxMainBg1ScrPtr();
    AT1_MI_CpuFillFast(0,screen,2048);
    PaletteFade_NullCallback(ctx+16);
    PaletteFade_NullCallback(ctx+1);
    return ctx;
}
