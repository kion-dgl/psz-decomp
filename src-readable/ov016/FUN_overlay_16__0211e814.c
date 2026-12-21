// FUN_overlay_16__0211e814 - readable. matched: src/ov016/FUN_overlay_16__0211e814.c
/* Decode the current video frame if the decoder is non-null, returning 1 on success. */
#define OV_SELF_0211E814
#include "psz_ov016.h"

int MovieDecoder_DecodeVideoFrame(void *decoder)
{
    if (!decoder)
        return 0;
    return OV_BOOL_TEST(MovieDecoder_DecodeFrame(decoder) == 1);
}
