// FUN_overlay_18__0211ef14 - readable. matched: src/ov018/FUN_overlay_18__0211ef14.c
/* Derive gender and class tier fields from the profile's selected class and race. */
#define OV_SELF_0211EF14
#include "psz_ov018.h"

void WirelessMenu_ProfileSyncClass(WirelessMenuProfile *profile)
{
    int class_idx = profile->class_id;
    if (class_idx >= 0 && class_idx < 14) {
        profile->gender = class_idx & 1;
        profile->class_tier = FieldHud_GetAdjustedTierHalf(class_idx, profile->race);
    }
}
