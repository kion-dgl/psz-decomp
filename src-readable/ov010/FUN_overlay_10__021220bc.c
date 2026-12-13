// FUN_overlay_10__021220bc - readable. matched: src/ov010/FUN_overlay_10__021220bc.c
/* Dispatch one of the seven WifiMenu submenu cleanup callbacks by menu ID. */
#define OV_SELF_021220BC
#include "psz_ov010.h"

void WifiMenu_DispatchCleanup(int menuId)
{
    if (menuId < 7) {
        WifiMenuCleanupFn cleanup = g_WifiMenu_CleanupTable[menuId];
        if (cleanup)
            cleanup();
    }
}
