// FUN_overlay_10__02121084 - readable. matched: src/ov010/FUN_overlay_10__02121084.c
/* Record the active submenu cursor row in the global WifiMenu controller. */
#define OV_SELF_02121084
#include "psz_ov010.h"

void WifiMenu_SetSubmenuCursor(int cursorRow)
{
    g_WifiMenu_Controller.submenuCursor = cursorRow;
}
