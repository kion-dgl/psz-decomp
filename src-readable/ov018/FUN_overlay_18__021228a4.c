// FUN_overlay_18__021228a4 - readable. matched: src/ov018/FUN_overlay_18__021228a4.c
/* Sync the current race/class cursor into the draft profile and render the panel sprites. */
#define OV_SELF_021228A4
#include "psz_ov018.h"

int WirelessMenu_ClassPanelUpdate(void *panel)
{
    WirelessMenu_ClassPanelSyncProfile(panel, &g_WirelessMenu_DraftProfile);
    WirelessMenu_ClassPanelRender(panel, &g_WirelessMenu_DraftProfile);
    return 0;
}
