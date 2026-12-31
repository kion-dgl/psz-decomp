// FUN_overlay_16__0211f1b8 - readable. matched: src/ov016/FUN_overlay_16__0211f1b8.c
/* Run the Mobiclip video frame decoder, record frame flags, and rotate the 6-frame decode ring. */
#define OV_SELF_0211F1B8
#include "psz_ov016.h"

int MovieDecoder_DecodeFrame(MovieDecoderDecodeView *decoder)
{
    unsigned char *state;
    unsigned int trailer_bytes;
    int ring_idx;
    if (decoder->frames_displayed > decoder->frames_decoded)
        return 0;
    state = decoder->codec_state;
    trailer_bytes = (OV16_DEREF_U16_PTR(state) & 0x8000) ? 4 : 0;
    OV_PTR_AT(unsigned char *, decoder->codec_state, 0) += decoder->decode_fn(state);
    if (decoder->format_tag[0] == 'N' && decoder->format_tag[1] == '3')
        OV_PTR_AT(unsigned char *, decoder->codec_state, 0) += trailer_bytes;
    decoder->frame_flags[decoder->decode_ring[0]] = OV_U32_AT(decoder->codec_state, 948);
    decoder->audio_packets_decoded = 0;
    decoder->audio_channel_cursor = 0;
    for (ring_idx = 0; ring_idx < 6; ring_idx++) {
        decoder->decode_ring[ring_idx] += 1;
        if (decoder->ring_capacity == decoder->decode_ring[ring_idx])
            decoder->decode_ring[ring_idx] = 0;
    }
    decoder->frames_decoded += 1;
    return 1;
}
