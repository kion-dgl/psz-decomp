// FUN_overlay_16__0211e7c0 - readable. matched: src/ov016/FUN_overlay_16__0211e7c0.c
/* Return the total frame count of the movie decoder, or zero if null. */
#define OV_SELF_0211E7C0
#include "psz_ov016.h"

unsigned int MovieDecoder_GetTotalFrames(void *decoder)
{
    if (!decoder)
        return 0;
    return MovieDecoder_GetFrameCountField(decoder);
}
