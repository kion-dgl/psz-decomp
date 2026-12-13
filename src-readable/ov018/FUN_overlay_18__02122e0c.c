// FUN_overlay_18__02122e0c - readable. matched: src/ov018/FUN_overlay_18__02122e0c.c
/* Copy the 8 appearance bytes plus Mag color from a profile into the stage snapshot buffer. */
#define OV_SELF_02122E0C
#include "psz_ov018.h"

void WirelessMenu_AppearanceCopyWithMag(unsigned char *dst_snapshot, const unsigned char *profile_bytes)
{
    WirelessMenu_AppearanceCopyFields(dst_snapshot, profile_bytes + 36);
    dst_snapshot[8] = profile_bytes[44];
}
