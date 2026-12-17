// FUN_overlay_16__0211f40c - readable. matched: src/ov016/FUN_overlay_16__0211f40c.c
/* Drop the next decoded frame by advancing the display count and wrapping the display ring index. */
#define OV_SELF_0211F40C
#include "psz_ov016.h"

int MovieDecoder_DropFrame(unsigned int *decoder)
{
    unsigned int displayed = decoder[39];
    if (displayed >= decoder[40])
        return 0;
    decoder[39] = displayed + 1;
    ++decoder[48];
    if (decoder[48] == decoder[41])
        decoder[48] = 0;
    return 1;
}
