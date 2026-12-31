// FUN_overlay_18__0211f014 - readable. matched: src/ov018/FUN_overlay_18__0211f014.c
/* Destroy the name-entry panel and its soft keyboard singleton. */
#define OV_SELF_0211F014
#include "psz_ov018.h"

void *WirelessMenu_NamePanelDtor(int *panel)
{
    panel[0] = OV_U32(g_WirelessMenu_NamePanelVtable);
    WirelessMenu_KbDestroy();
    return panel;
}
