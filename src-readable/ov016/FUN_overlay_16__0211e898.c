// FUN_overlay_16__0211e898 - readable. matched: src/ov016/FUN_overlay_16__0211e898.c
/* Decode one audio packet if the decoder is non-null, returning 1 on success. */
#define OV_SELF_0211E898
#include "psz_ov016.h"

int MovieDecoder_DecodeAudioPacket(void *decoder)
{
    if (!decoder)
        return 0;
    return OV_BOOL_TEST(MovieDecoder_DecodeAudioChunk(decoder) == 1);
}
