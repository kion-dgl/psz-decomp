// FUN_overlay_10__02120188 - readable. matched: src/ov010/FUN_overlay_10__02120188.c
/* Allocate and construct the global status-panel singleton if not yet created. */
#define OV_SELF_02120188
#include "psz_ov010.h"

void WifiMenu_StatusPanel_Create(void)
{
    if (!g_WifiMenu_StatusPanel) {
        void *panel = psz_new(152);
        if (panel)
            panel = WifiMenu_StatusPanel_Ctor(panel);
        g_WifiMenu_StatusPanel = panel;
    }
}
