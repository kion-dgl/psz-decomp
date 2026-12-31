// FUN_overlay_16__0211e790 - readable. matched: src/ov016/FUN_overlay_16__0211e790.c
/* Return the audio channel count of the movie decoder, or zero if null. */
#define OV_SELF_0211E790
#include "psz_ov016.h"

unsigned int MovieDecoder_GetAudioChannels(void *decoder)
{
    if (!decoder)
        return 0;
    return MovieDecoder_GetChannelCountField(decoder);
}
