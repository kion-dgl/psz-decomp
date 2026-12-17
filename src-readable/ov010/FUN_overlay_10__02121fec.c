// FUN_overlay_10__02121fec - readable. matched: src/ov010/FUN_overlay_10__02121fec.c
/* Allocate and construct the new-friend nickname entry screen (mode 2) for rawSlotIdx. */
#define OV_SELF_02121FEC
#include "psz_ov010.h"

void *WifiMenu_CreateNewFriendNameEntry(unsigned int rawSlotIdx)
{
    void *screen = psz_new(20);

    if (screen)
        screen = WifiMenu_NameEntry_Ctor(screen, 2, rawSlotIdx);
    return screen;
}
