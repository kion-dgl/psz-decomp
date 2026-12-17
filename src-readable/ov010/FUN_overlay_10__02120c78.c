// FUN_overlay_10__02120c78 - readable. matched: src/ov010/FUN_overlay_10__02120c78.c
/* Construct the nickname-entry screen, open the software keyboard, and pre-fill existing text. */
#define OV_SELF_02120C78
#include "psz_ov010.h"

void *WifiMenu_NameEntry_Ctor(WifiMenuNameEntry *screen, int entryMode, int friendIdx)
{
    int kbConfig[2];
    char *initialName;

    screen->vtable = OV_U32(g_WifiMenu_NameEntryVtable);
    screen->state = 0;
    screen->mode = 0;
    screen->friendIndex = friendIdx;
    screen->inputHandled = 0;
    if (entryMode >= 0 && entryMode < 3)
        screen->mode = entryMode;
    kbConfig[0] = 0;
    kbConfig[1] = -1;
    kbConfig[0] = 1;
    WifiMenu_Kb_CreateSingleton(kbConfig);
    initialName = 0;
    switch (screen->mode) {
    case 1: {
        char *friendRecord = WifiRoster_GetActiveRecordByOrdinal(screen->friendIndex);
        if (friendRecord)
            initialName = friendRecord + 16;
        break;
    }
    case 2:
        break;
    default:
        initialName = OV_CPTR(WifiRoster_GetStatusBlockPtr());
        break;
    }
    if (initialName)
        WifiMenu_Kb_SetWideText(WifiMenu_Kb_GetOrCreate(), initialName, 9);
    WifiMenu_NameEntry_RefreshPrompt(screen);
    return screen;
}
