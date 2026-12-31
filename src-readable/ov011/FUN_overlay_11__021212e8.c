// FUN_overlay_11__021212e8 - readable. matched: src/ov011/FUN_overlay_11__021212e8.c
/* Allocate and construct the character name entry panel. */
#define OV_SELF_021212E8
#include "psz_ov011.h"

void *CharCreate_CreateNamePanel(void)
{
    void *panel = psz_new(12);
    if (panel)
        return CharCreate_NamePanelCtor(panel);
    return panel;
}
