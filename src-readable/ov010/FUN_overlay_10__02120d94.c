// FUN_overlay_10__02120d94 - readable. matched: src/ov010/FUN_overlay_10__02120d94.c
/* Forward cancel/backspace input to the software keyboard while in editing state. */
#define OV_SELF_02120D94
#include "psz_ov010.h"

int WifiMenu_NameEntry_Cancel(WifiMenuNameEntry *screen)
{
    if (!screen->state) {
        screen->inputHandled = 1;
        return WifiMenu_Kb_CancelOrBackspace(WifiMenu_Kb_GetOrCreate());
    }
    return 0;
}
