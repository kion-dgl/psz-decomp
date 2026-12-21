// FUN_overlay_16__0211e7a8 - readable. matched: src/ov016/FUN_overlay_16__0211e7a8.c
/* Return the fixed-point frame rate of the movie decoder, or zero if null. */
#define OV_SELF_0211E7A8
#include "psz_ov016.h"

unsigned int MovieDecoder_GetFpsFixed(void *decoder)
{
    if (!decoder)
        return 0;
    return MovieDecoder_GetFpsField(decoder);
}
