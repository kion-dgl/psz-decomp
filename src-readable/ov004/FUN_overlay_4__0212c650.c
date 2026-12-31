// FUN_overlay_4__0212c650 - readable. matched: src/ov004/FUN_overlay_4__0212c650.c
/* Configure the party menu text canvas from its 32-byte template and clear it. */
#define OV_SELF_0212C650
#include "psz_ov004.h"

void FieldHud_PartyMenuInitCanvas(void **menu)
{
    if (menu[0]) {
        FieldHudTemplate32 desc;
        PaletteFade_UploadBlackPltt(menu[0], 1);
        desc = OV_PTR_AT(const FieldHudTemplate32, g_FieldHud_PartyMenuCanvasDesc, 0);
        TextCanvas_InitFromDesc(menu[0], &desc);
        TextBoxCanvas_ClearSurface(menu[0], 0);
    }
}
