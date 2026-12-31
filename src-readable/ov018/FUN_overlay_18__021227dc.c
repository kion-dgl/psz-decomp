// FUN_overlay_18__021227dc - readable. matched: src/ov018/FUN_overlay_18__021227dc.c
/* Map a profile's race and class ID into a portrait resource category and scene index. */
#define OV_SELF_021227DC
#include "psz_ov018.h"

void WirelessMenu_BackdropResolveClass(void *unused_backdrop, int *out_category, int *out_scene,
                                       WirelessMenuProfile *profile)
{
    int race_idx = profile->race;
    if (race_idx >= 0 && race_idx < 3) {
        if (profile->class_id == 255) {
            *out_category = 0;
            *out_scene = g_WirelessMenu_BackdropResTable.race_frames[profile->race];
        } else {
            *out_category = race_idx + 1;
            *out_scene = FieldHud_SubtractTierBase(profile->class_id, profile->race);
        }
    }
}
