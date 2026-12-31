// FUN_overlay_18__0211ef40 - readable. matched: src/ov018/FUN_overlay_18__0211ef40.c
/* Look up the voice ID byte for the profile's class and voice slot index. */
#define OV_SELF_0211EF40
#include "psz_ov018.h"

unsigned char WirelessMenu_ProfileLookupVoiceId(WirelessMenuProfile *profile, int slot_idx)
{
    if (slot_idx >= 0 && OV_U32(slot_idx) < 8) {
        unsigned int class_idx = profile->class_id;
        if (class_idx < 14)
            return OV_U8(g_WirelessMenu_VoiceIdTable[class_idx][slot_idx].first);
    }
    return 0xff;
}
