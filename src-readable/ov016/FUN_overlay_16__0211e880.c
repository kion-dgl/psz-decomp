// FUN_overlay_16__0211e880 - readable. matched: src/ov016/FUN_overlay_16__0211e880.c
/* Return the pending audio packet count for the current frame, or zero if null. */
#define OV_SELF_0211E880
#include "psz_ov016.h"

unsigned int MovieDecoder_GetPendingAudioPackets(void *decoder)
{
    if (!decoder)
        return 0;
    return MovieDecoder_GetActiveAudioPackets(decoder);
}
