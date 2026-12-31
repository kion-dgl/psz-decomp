// FUN_overlay_14__02120ec0 - readable. matched: src/ov014/FUN_overlay_14__02120ec0.c
/* Deleting destructor for the character selection panel. */
#define OV_SELF_02120EC0
#include "psz_ov014.h"

void *MainMenu_CharSelectDelDtor(MainMenuCharSelect *panel)
{
    crt_destroy_array(panel->cards, 3, 72, OV_VPTR(OV_U32(MainMenu_SlotCardDtor)));
    psz_delete(panel);
    return panel;
}
