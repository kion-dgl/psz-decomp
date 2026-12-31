// FUN_overlay_4__0212b030 - readable. matched: src/ov004/FUN_overlay_4__0212b030.c
/* Configure the target HUD text canvas from its 32-byte template and clear it. */
#define OV_SELF_0212B030
#include "psz_ov004.h"

void FieldHud_TargetHudInitCanvas(int *p)
{
    FieldHudTemplate32 t;
    if (p[0]) {
        PaletteFade_UploadBlackPltt(OV_VPTR(p[0]), 1);
        t=*(FieldHudTemplate32 *)((unsigned int)g_FieldHud_TargetCanvasDesc);
        TextCanvas_InitFromDesc(OV_VPTR(p[0]), &t);
        TextBoxCanvas_ClearSurface(OV_VPTR(p[0]), 0);
        p[1]=0;
    }
}
