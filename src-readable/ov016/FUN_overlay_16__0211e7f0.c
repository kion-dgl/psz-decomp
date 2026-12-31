// FUN_overlay_16__0211e7f0 - readable. matched: src/ov016/FUN_overlay_16__0211e7f0.c
/* Advance the decoder to the next packet if non-null, returning 1 on success. */
#define OV_SELF_0211E7F0
#include "psz_ov016.h"

int MovieDecoder_BeginFrame(void *decoder)
{
    if (!decoder)
        return 0;
    return OV_BOOL_TEST(MovieDecoder_AdvancePacket(decoder) == 1);
}
