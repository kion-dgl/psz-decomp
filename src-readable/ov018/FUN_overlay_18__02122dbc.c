// FUN_overlay_18__02122dbc - readable. matched: src/ov018/FUN_overlay_18__02122dbc.c
/* Compare a cached 6-byte appearance tuple against a profile's current appearance fields. */
#define OV_SELF_02122DBC
#include "psz_ov018.h"

int WirelessMenu_AppearanceMatches(const unsigned char *cached, const WirelessMenuProfile *profile)
{
    if (cached[0] == profile->class_id && cached[1] == profile->head_type
        && cached[2] == profile->hair_color && cached[4] == profile->costume_color
        && cached[3] == profile->skin_tone && cached[5] == profile->voice_id)
        return 1;
    return 0;
}
