// FUN_overlay_18__0211eee4 - readable. matched: src/ov018/FUN_overlay_18__0211eee4.c
/* Reset a profile's class, appearance indices, voice ID, and Mag color to defaults. */
#define OV_SELF_0211EEE4
#include "psz_ov018.h"

void WirelessMenu_ProfileResetAppearance(WirelessMenuProfile *profile)
{
    profile->class_id = 255;
    profile->head_type = 0;
    profile->hair_color = 0;
    profile->skin_tone = 0;
    profile->costume_color = 0;
    profile->voice_id = 254;
    profile->mag_color = 0;
}
