// FUN_overlay_18__02122820 - readable. matched: src/ov018/FUN_overlay_18__02122820.c
/* Advance from race selection to class selection, or commit the class and preload voices. */
#define OV_SELF_02122820
#include "psz_ov018.h"

int WirelessMenu_ClassPanelOnConfirm(int *panel, short *out_event)
{
    if (!panel[9]) {
        panel[9] = panel[1] + 1;
        panel[2] = g_WirelessMenu_RaceClassCountData[g_WirelessMenu_ClassResTable.race_map[panel[1]]];
        panel[1] = 0;
    } else {
        out_event[0] = 5;
        out_event[1] = 1;
        WirelessMenu_ProfilePreloadVoices(&g_WirelessMenu_DraftProfile);
    }
    return 1;
}
