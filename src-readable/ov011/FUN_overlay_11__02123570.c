// FUN_overlay_11__02123570 - readable. matched: src/ov011/FUN_overlay_11__02123570.c
/* Destruct the character confirmation dialog panel via its base SubBgMenu destructor. */
#define OV_SELF_02123570
#include "psz_ov011.h"

char *CharCreate_ConfirmPanelDtor(char *panel)
{
    SubBgMenu_DtorB(panel);
    return panel;
}
