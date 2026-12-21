// FUN_overlay_18__02122a30 - readable. matched: src/ov018/FUN_overlay_18__02122a30.c
/* Write the selected race or class index into the draft profile and synchronize derived fields. */
#define OV_SELF_02122A30
#include "psz_ov018.h"

void WirelessMenu_ClassPanelSyncProfile(int *panel, WirelessMenuProfile *profile)
{
    int sel_idx = panel[1];
    if (panel[9] == 0) {
        profile->race = g_WirelessMenu_ClassResTable.race_map[sel_idx];
        sel_idx = 255;
    } else
        sel_idx += g_WirelessMenu_RaceClassBase[profile->race];
    profile->class_id = sel_idx;
    OV018_CALL_THUMB_VOID(g_WirelessMenu_ProfileSyncThumb, profile);
}
