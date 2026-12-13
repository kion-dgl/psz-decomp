// FUN_overlay_14__02120ea8 - readable. matched: src/ov014/FUN_overlay_14__02120ea8.c
/* Destruct the character selection panel by destroying its 3 embedded slot cards. */
#define OV_SELF_02120EA8
#include "psz_ov014.h"

void *MainMenu_CharSelectDtor(MainMenuCharSelect *panel)
{
    crt_destroy_array(panel->cards, 3, 72, OV_VPTR(OV_U32(MainMenu_SlotCardDtor)));
    return panel;
}
