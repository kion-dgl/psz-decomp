// FUN_overlay_10__021201ac - readable. matched: src/ov010/FUN_overlay_10__021201ac.c
/* Destroy the global status-panel singleton via its deleting destructor and clear its slot. */
#define OV_SELF_021201AC
#include "psz_ov010.h"

void WifiMenu_StatusPanel_Destroy(void)
{
    WifiMenuObjDestroy1 *panel = OV_PTR(WifiMenuObjDestroy1 *, g_WifiMenu_StatusPanel);

    if (panel) {
        if (panel) {
            if (panel)
                panel->vtable->destroy(panel);
            g_WifiMenu_StatusPanel = 0;
        }
    }
}
