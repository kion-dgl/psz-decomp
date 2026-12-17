// FUN_overlay_18__021228c0 - readable. matched: src/ov018/FUN_overlay_18__021228c0.c
/* Construct the race/class selection panel, restoring prior selection state if already chosen. */
#define OV_SELF_021228C0
#define OV018_ARM_ZERO_BYTES
#include "psz_ov018.h"

void *WirelessMenu_ClassPanelCtor(WirelessMenuClassPanel *panel)
{
    int slot_idx;
    WirelessMenuProfile *profile;
    ShopRangeCursor_Ctor(panel, 3, 1);
    panel->vtable = g_WirelessMenu_ClassPanelVtable;
    G2dBgLayer_Ctor(&panel->bg_ctx);
    FbMem_ZeroBytes(panel->sprite_handles, 16);
    panel->sub_stage = 0;
    for (slot_idx = 0; slot_idx < 4; slot_idx++)
        panel->sprite_handles[slot_idx] = -1;
    profile = &g_WirelessMenu_DraftProfile;
    if (g_WirelessMenu_DraftRace[0] >= 0) {
        int race_idx = OV_PTR(WirelessMenuVProfile *, profile)->race;
        if (race_idx < 3 && OV_PTR(WirelessMenuVProfile *, profile)->class_id != 255) {
            panel->sub_stage = g_WirelessMenu_RaceToSlotIndex[race_idx] + 1;
            {
                int cur_race = profile->race;
                unsigned int class_off = profile->class_id - g_WirelessMenu_RaceClassBase[cur_race];
                panel->option_count = g_WirelessMenu_RaceClassCount[cur_race];
                panel->cursor = class_off;
            }
        }
    }
    WirelessMenu_ClassPanelLoadRes(panel);
    return panel;
}
