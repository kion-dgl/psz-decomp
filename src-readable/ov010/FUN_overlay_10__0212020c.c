// FUN_overlay_10__0212020c - readable. matched: src/ov010/FUN_overlay_10__0212020c.c
/* Construct the status panel, installing its primary and secondary interface vtables. */
#define OV_SELF_0212020C
#include "psz_ov010.h"

void *WifiMenu_StatusPanel_Ctor(unsigned int *panel)
{
    WifiMenu_Panel_Ctor(panel, 1);
    panel[36] = OV_U32(g_WifiMenu_StatusPanelBaseIfaceVtbl);
    panel[0] = OV_U32(g_WifiMenu_StatusPanelVtable);
    panel[36] = OV_U32(g_WifiMenu_StatusPanelIfaceVtable);
    panel[37] = 1;
    return panel;
}
