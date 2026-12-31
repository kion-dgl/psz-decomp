// FUN_overlay_11__021212fc - readable. matched: src/ov011/FUN_overlay_11__021212fc.c
/* Allocate and construct the appearance customization panel. */
#define OV_SELF_021212FC
#include "psz_ov011.h"

void *CharCreate_CreateCustomizePanel(void)
{
    void *panel = psz_new(96);
    if (panel)
        return CharCreate_CustomizeCtor(panel);
    return panel;
}
