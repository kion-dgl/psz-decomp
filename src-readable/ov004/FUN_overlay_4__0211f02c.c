// FUN_overlay_4__0211f02c - readable. matched: src/ov004/FUN_overlay_4__0211f02c.c
/* Allocate and configure the party status bar text canvas from its template. */
#define OV_SELF_0211F02C
#include "psz_ov004.h"

void FieldHud_PartyBarInitTextCanvas(unsigned char *self)
{
    void *p=psz_new(60);
    FieldHudTemplate32 config;
    if (p)p=PaletteFade_Ctor(p);
    OV_VPTR_AT(self, 136)=p;
    if (OV_VPTR_AT(self, 136)) {
        PaletteFade_UploadBlackPltt(OV_VPTR_AT(self, 136), 1);
        config=*(const FieldHudTemplate32 *)((unsigned int)g_FieldHud_PartyBarCanvasDesc);
        TextCanvas_InitFromDesc(OV_VPTR_AT(self, 136), &config);
        TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 136), 0);
    }
}
