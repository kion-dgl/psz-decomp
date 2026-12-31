// FUN_overlay_16__0211f03c - readable. matched: src/ov016/FUN_overlay_16__0211f03c.c
/* Read the audio sample rate field (offset 0x20) from a Mobiclip decoder. */
#define OV_SELF_0211F03C
#include "psz_ov016.h"

int MovieDecoder_GetSampleRateField(int *decoder_words)
{
    return decoder_words[8];
}
