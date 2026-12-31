// FUN_overlay_4__02129814 - readable. matched: src/ov004/FUN_overlay_4__02129814.c
/* Apply both layout templates to the save menu text canvases and clear them. */
#define OV_SELF_02129814
#include "psz_ov004.h"

void FieldHud_SaveMenuInitCanvases(void **canvases)
{
    FieldHudTemplate32 desc_a, desc_b;

    PaletteFade_UploadBlackPltt(canvases[0], 1);
    PaletteFade_UploadBlackPltt(canvases[1], 1);
    desc_a = OV_PTR_AT(FieldHudTemplate32, g_FieldHud_SaveCanvasDescA, 0);
    desc_b = OV_PTR_AT(FieldHudTemplate32, g_FieldHud_SaveCanvasDescB, 0);
    TextCanvas_InitFromDesc(canvases[0], &desc_a);
    TextCanvas_InitFromDesc(canvases[1], &desc_b);
    TextBoxCanvas_ClearSurface(canvases[0], 0);
    TextBoxCanvas_ClearSurface(canvases[1], 0);
}
