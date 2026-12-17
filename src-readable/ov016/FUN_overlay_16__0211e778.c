// FUN_overlay_16__0211e778 - readable. matched: src/ov016/FUN_overlay_16__0211e778.c
/* Return the audio sample rate of the movie decoder, or zero if null. */
#define OV_SELF_0211E778
#include "psz_ov016.h"

unsigned int MovieDecoder_GetAudioSampleRate(void *decoder)
{
    if (!decoder)
        return 0;
    return MovieDecoder_GetSampleRateField(decoder);
}
