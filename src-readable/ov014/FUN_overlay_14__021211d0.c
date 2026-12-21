// FUN_overlay_14__021211d0 - readable. matched: src/ov014/FUN_overlay_14__021211d0.c
/* Deleting destructor for the main mode select panel. */
#define OV_SELF_021211D0
#include "psz_ov014.h"

void *MainMenu_ModeSelectDelDtor(void *panel)
{
    psz_delete(panel);
    return panel;
}
