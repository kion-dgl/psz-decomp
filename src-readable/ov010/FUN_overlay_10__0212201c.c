// FUN_overlay_10__0212201c - readable. matched: src/ov010/FUN_overlay_10__0212201c.c
/* Allocate and construct the edit-friend nickname entry screen (mode 1) for activeOrdinal. */
#define OV_SELF_0212201C
#include "psz_ov010.h"

void *WifiMenu_CreateEditFriendNameEntry(unsigned int activeOrdinal)
{
    void *screen = psz_new(20);

    if (screen)
        screen = WifiMenu_NameEntry_Ctor(screen, 1, activeOrdinal);
    return screen;
}
