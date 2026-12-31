// FUN_overlay_10__02121fd4 - readable. matched: src/ov010/FUN_overlay_10__02121fd4.c
/* Allocate and construct the local-nickname entry screen (mode 0). */
#define OV_SELF_02121FD4
#include "psz_ov010.h"

void *WifiMenu_CreateLocalNameEntry(void)
{
    void *screen = psz_new(20);

    if (screen)
        return WifiMenu_NameEntry_Ctor(screen, 0, -1);
    return screen;
}
