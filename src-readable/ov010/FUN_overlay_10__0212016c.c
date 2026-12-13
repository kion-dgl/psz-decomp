// FUN_overlay_10__0212016c - readable. matched: src/ov010/FUN_overlay_10__0212016c.c
/* Return the secondary interface subobject (+0x90) of the global status panel singleton. */
#define OV_SELF_0212016C
#include "psz_ov010.h"

void *WifiMenu_StatusPanel_GetInterface(void)
{
    char *panel = OV_CPTR(g_WifiMenu_StatusPanel);

    if (panel)
        panel += 144;
    return panel;
}
