// FUN_overlay_4__0212ac78 - readable. matched: src/ov004/FUN_overlay_4__0212ac78.c
/* Apply both layout templates to the quit confirmation text canvases and clear them. */
#define OV_SELF_0212AC78
#include "psz_ov004.h"

void FieldHud_QuitMenuInitCanvases(void **menu)
{
    FieldHudTemplate32 desc_a, desc_b;

    if (menu[3]) {
        PaletteFade_UploadBlackPltt(menu[3], 1);
        desc_a = OV_PTR_AT(FieldHudTemplate32, g_FieldHud_QuitCanvasDescB, 0);
        TextCanvas_InitFromDesc(menu[3], &desc_a);
        TextBoxCanvas_ClearSurface(menu[3], 0);
    }
    if (menu[4]) {
        PaletteFade_UploadBlackPltt(menu[4], 1);
        desc_b = OV_PTR_AT(FieldHudTemplate32, g_FieldHud_QuitCanvasDescA, 0);
        TextCanvas_InitFromDesc(menu[4], &desc_b);
        TextBoxCanvas_ClearSurface(menu[4], 0);
    }
}
