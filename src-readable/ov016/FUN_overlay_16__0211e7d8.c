// FUN_overlay_16__0211e7d8 - readable. matched: src/ov016/FUN_overlay_16__0211e7d8.c
/* Return the PCM samples per audio packet for the movie decoder, or zero if null. */
#define OV_SELF_0211E7D8
#include "psz_ov016.h"

unsigned int MovieDecoder_GetAudioSamplesPerPkt(void *decoder)
{
    if (!decoder)
        return 0;
    return MovieDecoder_GetAudioFrameSamples(decoder);
}
