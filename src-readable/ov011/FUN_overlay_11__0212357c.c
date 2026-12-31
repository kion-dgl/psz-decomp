// FUN_overlay_11__0212357c - readable. matched: src/ov011/FUN_overlay_11__0212357c.c
/* Deleting destructor for the character confirmation dialog panel. */
#define OV_SELF_0212357C
#include "psz_ov011.h"

char *CharCreate_ConfirmPanelDelDtor(char *panel)
{
    SubBgMenu_DtorB(panel);
    psz_delete(panel);
    return panel;
}
