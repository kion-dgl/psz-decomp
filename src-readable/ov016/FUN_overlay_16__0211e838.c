// FUN_overlay_16__0211e838 - readable. matched: src/ov016/FUN_overlay_16__0211e838.c
/* Convert and blit the decoded video frame if the decoder is non-null, returning 1 on success. */
#define OV_SELF_0211E838
#include "psz_ov016.h"

int MovieDecoder_ConvertVideoFrame(void *decoder)
{
    if (!decoder)
        return 0;
    return OV_BOOL_TEST(MovieDecoder_BlitFrame(decoder) == 1);
}
