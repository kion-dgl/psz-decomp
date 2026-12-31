// FUN_overlay_16__0211f044 - readable. matched: src/ov016/FUN_overlay_16__0211f044.c
/* Read the audio channel count field (offset 0x1e) from a Mobiclip decoder. */
#define OV_SELF_0211F044
#include "psz_ov016.h"

int MovieDecoder_GetChannelCountField(unsigned short *decoder_halves)
{
    return decoder_halves[15];
}
