// FUN_overlay_16__0211f45c - readable. matched: src/ov016/FUN_overlay_16__0211f45c.c
/* Decode one audio packet into the target PCM buffer using codec 1 or codec 2 and advance cursors. */
#define OV_SELF_0211F45C
#include "psz_ov016.h"

int MovieDecoder_DecodeAudioChunk(unsigned char *decoder, unsigned int pcm_out_addr)
{
    unsigned int bytes_consumed;
    if (OV_U32_AT(decoder, 200) == OV_U32_AT(decoder, 196))
        return 0;
    if (!OV_U16_AT(decoder, 28))
        return 0;
    if (OV_U16_AT(decoder, 28) == 1) {
        unsigned int bitstream_addr = OV16_DEREF_U32_PTR_AT(decoder, 52);
        OV_U32_AT(OV_PTR_AT(unsigned char *, decoder, 88) + OV_U32_AT(decoder, 204) * OV16_AUDIO_CH_STRIDE, 0) = bitstream_addr;
        OV_U32_AT(OV_PTR_AT(unsigned char *, decoder, 88) + OV_U32_AT(decoder, 204) * OV16_AUDIO_CH_STRIDE, 4) = pcm_out_addr;
        bytes_consumed = MovieAudio_DecodeCodec1(OV_PTR_AT(unsigned char *, decoder, 88) + OV_U32_AT(decoder, 204) * OV16_AUDIO_CH_STRIDE);
        OV16_DEREF_U32_PTR_AT(decoder, 52) += bytes_consumed;
    } else {
        unsigned int bitstream_addr = OV16_DEREF_U32_PTR_AT(decoder, 52);
        OV_U32_AT(OV_PTR_AT(unsigned char *, decoder, 88) + OV_U32_AT(decoder, 204) * OV16_AUDIO_CH_STRIDE, 0) = bitstream_addr;
        OV_U32_AT(OV_PTR_AT(unsigned char *, decoder, 88) + OV_U32_AT(decoder, 204) * OV16_AUDIO_CH_STRIDE, 4) = pcm_out_addr;
        MovieAudio_DecodeCodec2(OV_PTR_AT(unsigned char *, decoder, 88) + OV_U32_AT(decoder, 204) * OV16_AUDIO_CH_STRIDE);
        OV16_DEREF_U32_PTR_AT(decoder, 52) += 40;
    }
    ++OV_U32_AT(decoder, 204);
    if (OV_U32_AT(decoder, 204) == OV_U16_AT(decoder, 30))
        OV_U32_AT(decoder, 204) = 0;
    ++OV_U32_AT(decoder, 200);
    return 1;
}
