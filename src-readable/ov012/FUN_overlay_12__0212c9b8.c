// FUN_overlay_12__0212c9b8 - readable. matched: src/ov012/FUN_overlay_12__0212c9b8.c
/* Initialize and clear the secondary (sub-screen) facility text canvas. */
#define OV_SELF_0212C9B8
#include "psz_ov012_b.h"

void CityFacB_TextMgr_InitSubCanvas(void) {
    char *ptr=g_CityFacB_TextMgrPtr;
    T cfg;
    if(ptr) {
        int flag=(*OV_S32PTR(ptr))?E0:E1;
        cfg=*OV_PTR(T *, OV012B_SYM_U32(g_CityFacB_SubTextCanvasDesc));
        cfg.v[7]=flag;
        TextCanvas_InitFromDesc(ptr+64,&cfg);
        TextBoxCanvas_ClearSurface(g_CityFacB_TextMgrPtr+64,0);
    }
}
