// FUN_overlay_18__0211ef68 - readable. matched: src/ov018/FUN_overlay_18__0211ef68.c
/* Look up the preview sound cue ID for the profile's class and voice slot index. */
#define OV_SELF_0211EF68
#include "psz_ov018.h"

int WirelessMenu_ProfileLookupVoiceCue(WirelessMenuProfile *profile, int slot_idx)
{
    if (slot_idx >= 0 && OV_U32(slot_idx) < 8) {
        unsigned int class_idx = profile->class_id;
        if (class_idx < 14)
            return g_WirelessMenu_VoiceCueTable[class_idx][slot_idx].first;
    }
    return -1;
}
