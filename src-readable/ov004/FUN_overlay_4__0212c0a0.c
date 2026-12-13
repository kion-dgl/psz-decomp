// FUN_overlay_4__0212c0a0 - readable. matched: src/ov004/FUN_overlay_4__0212c0a0.c
/* Apply both layout templates to the quest info text canvases and clear them. */
#define OV_SELF_0212C0A0
#include "psz_ov004.h"

void FieldHud_QuestInfoInitCanvases(void **canvases)
{
    FieldHudTemplate32 desc_a, desc_b;

    if (canvases[0]) {
        PaletteFade_UploadBlackPltt(canvases[0], 1);
        desc_a = OV_PTR_AT(FieldHudTemplate32, g_FieldHud_QuestCanvasDescB, 0);
        TextCanvas_InitFromDesc(canvases[0], &desc_a);
        TextBoxCanvas_ClearSurface(canvases[0], 0);
    }
    if (canvases[1]) {
        PaletteFade_UploadBlackPltt(canvases[1], 1);
        desc_b = OV_PTR_AT(FieldHudTemplate32, g_FieldHud_QuestCanvasDescA, 0);
        TextCanvas_InitFromDesc(canvases[1], &desc_b);
        TextBoxCanvas_ClearSurface(canvases[1], 0);
    }
}
