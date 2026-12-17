// FUN_overlay_18__0211f028 - readable. matched: src/ov018/FUN_overlay_18__0211f028.c
/* Deleting destructor for the name-entry panel. */
#define OV_SELF_0211F028
#include "psz_ov018.h"

void *WirelessMenu_NamePanelDeletingDtor(unsigned int *panel)
{
    panel[0] = OV_U32(g_WirelessMenu_NamePanelVtable);
    WirelessMenu_KbDestroy();
    psz_delete(panel);
    return panel;
}
