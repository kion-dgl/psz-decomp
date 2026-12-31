// FUN_overlay_4__0212d080 - readable. matched: src/ov004/FUN_overlay_4__0212d080.c
/* Configure the NPC tactics text canvas from its 32-byte template and clear it. */
#define OV_SELF_0212D080
#include "psz_ov004.h"

void FieldHud_OptionMenuInitCanvas(int *menu)
{
    FieldHudTemplate32 desc;

    PaletteFade_UploadBlackPltt(menu + 1, 1);
    desc = OV_PTR_AT(const FieldHudTemplate32, g_FieldHud_OptionCanvasDesc, 0);
    TextCanvas_InitFromDesc(menu + 1, &desc);
    TextBoxCanvas_ClearSurface(menu + 1, 0);
}
