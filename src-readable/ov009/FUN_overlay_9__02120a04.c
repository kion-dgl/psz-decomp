// FUN_overlay_9__02120a04 - readable. matched: src/ov009/FUN_overlay_9__02120a04.c
/* Clear a filter-menu header text slot and render the supplied status string if non-null. */
#define OV_SELF_02120A04
#include "psz_ov009.h"

void OptionMenu_FilterMenuDrawHeader(char *menu, int slot_idx, const char *header_text)
{
    if (slot_idx < 1) {
        void *canvas = menu + 60 + slot_idx * 60;

        TextBoxCanvas_ClearSurface(canvas, 0);
        if (header_text)
            TextLayer_DrawControlStr(canvas, header_text, 128, 0, 2);
    }
}
