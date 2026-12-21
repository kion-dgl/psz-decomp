// FUN_overlay_11__021212d4 - readable. matched: src/ov011/FUN_overlay_11__021212d4.c
/* Allocate and construct the character-creation confirmation dialog panel. */
#define OV_SELF_021212D4
#include "psz_ov011.h"

void *CharCreate_CreateConfirmPanel(void)
{
    void *panel = psz_new(112);
    if (panel)
        return CharCreate_ConfirmPanelCtor(panel);
    return panel;
}
