// FUN_overlay_16__0211f05c - readable. matched: src/ov016/FUN_overlay_16__0211f05c.c
/* Return 0 if silent, 128 if audio table offset is present, or 256 samples per audio frame. */
#define OV_SELF_0211F05C
#include "psz_ov016.h"

unsigned int MovieDecoder_GetAudioFrameSamples(unsigned int *decoder_words)
{
    if (!decoder_words[8])
        return 0;
    return decoder_words[10] ? 128 : 256;
}
