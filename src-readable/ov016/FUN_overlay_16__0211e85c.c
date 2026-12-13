// FUN_overlay_16__0211e85c - readable. matched: src/ov016/FUN_overlay_16__0211e85c.c
/* Skip displaying the current video frame if the decoder is non-null, returning 1 on success. */
#define OV_SELF_0211E85C
#include "psz_ov016.h"

int MovieDecoder_SkipVideoFrame(void *decoder)
{
    if (!decoder)
        return 0;
    return OV_BOOL_TEST(MovieDecoder_DropFrame(decoder) == 1);
}
