// FUN_overlay_4__02124eb0 - readable. matched: src/ov004/FUN_overlay_4__02124eb0.c
/* Allocate and configure the inventory menu text canvas from its template. */
#define OV_SELF_02124EB0
#include "psz_ov004.h"

void FieldHud_ItemMenuInitTextCanvas(unsigned char *self)
{
    void *p=psz_new(60);
    FieldHudTemplate32 config;
    if (p)p=PaletteFade_Ctor(p);
    OV_VPTR_AT(self, 160)=p;
    if (OV_VPTR_AT(self, 160)) {
        PaletteFade_UploadBlackPltt(OV_VPTR_AT(self, 160), 1);
        config=*(const FieldHudTemplate32 *)((unsigned int)g_FieldHud_ItemMenuCanvasDesc);
        TextCanvas_InitFromDesc(OV_VPTR_AT(self, 160), &config);
        TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 160), 0);
        OV_U32_AT(self, 188)|=2;
    }
}
