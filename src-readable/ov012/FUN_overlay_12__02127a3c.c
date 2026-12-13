// FUN_overlay_12__02127a3c - readable. matched: src/ov012/FUN_overlay_12__02127a3c.c
/* Recreate the Custom Shop menu text canvas and clear its surface. */
#define OV_SELF_02127A3C
#include "psz_ov012_b.h"

void CityFacB_CustomMenu_RecreateTextCanvas(char *obj) {
    void *ptr=*OV012B_VPPTR((obj+16));
    Config config;
    if(ptr) {
        if(ptr)OV012B_VCALL1_PTR(ptr);
        *OV012B_VPPTR((obj+16))=0;
    }
    ptr=psz_new(60);
    if(ptr)ptr=PaletteFade_Ctor(ptr);
    *OV012B_VPPTR((obj+16))=ptr;
    if(ptr) {
        config=*OV_PTR(Config *, OV012B_SYM_U32(g_CityFacB_CustomCanvasDesc));
        TextCanvas_InitFromDesc(*OV012B_VPPTR((obj+16)),&config);
        TextBoxCanvas_ClearSurface(*OV012B_VPPTR((obj+16)),0);
    }
}
