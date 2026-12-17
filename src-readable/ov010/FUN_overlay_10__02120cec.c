// FUN_overlay_10__02120cec - readable. matched: src/ov010/FUN_overlay_10__02120cec.c
/* Non-deleting destructor for the nickname-entry screen; destroys the software keyboard. */
#define OV_SELF_02120CEC
#include "psz_ov010.h"

void *WifiMenu_NameEntry_Dtor(WifiMenuNameEntry *screen)
{
    screen->vtable = OV_U32(g_WifiMenu_NameEntryVtable);
    WifiMenu_Kb_DestroySingleton();
    return screen;
}
