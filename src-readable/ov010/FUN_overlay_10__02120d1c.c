// FUN_overlay_10__02120d1c - readable. matched: src/ov010/FUN_overlay_10__02120d1c.c
/* Forward directional input to the software keyboard while the nickname screen is in editing state. */
#define OV_SELF_02120D1C
#include "psz_ov010.h"

int WifiMenu_NameEntry_MoveCursor(WifiMenuNameEntry *screen, unsigned int unusedArg, unsigned int direction)
{
    if (!screen->state) {
        screen->inputHandled = 1;
        return WifiMenu_Kb_MoveCursor(WifiMenu_Kb_GetOrCreate(), direction);
    }
    return 0;
}
