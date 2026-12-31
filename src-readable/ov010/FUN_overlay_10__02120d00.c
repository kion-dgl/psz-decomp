// FUN_overlay_10__02120d00 - readable. matched: src/ov010/FUN_overlay_10__02120d00.c
/* Deleting destructor for the nickname-entry screen; destroys the keyboard and frees self. */
#define OV_SELF_02120D00
#include "psz_ov010.h"

void *WifiMenu_NameEntry_DeletingDtor(WifiMenuNameEntry *screen)
{
    screen->vtable = OV_U32(g_WifiMenu_NameEntryVtable);
    WifiMenu_Kb_DestroySingleton();
    psz_delete(screen);
    return screen;
}
