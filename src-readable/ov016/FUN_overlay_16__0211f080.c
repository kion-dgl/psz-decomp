// FUN_overlay_16__0211f080 - readable. matched: src/ov016/FUN_overlay_16__0211f080.c
/* Swap packet double-buffers, sync and prefetch the next stream packet, and bind decode ring planes. */
#define OV_SELF_0211F080
#include "psz_ov016.h"

#ifdef __cplusplus
extern "C" {
#endif

int MovieDecoder_AdvancePacket(MovieDecoderAdvanceLayout *decoder)
{
    int prev_buf, ring_idx, cur_buf;
    unsigned int next_header;
    if (decoder->frame_read_count == decoder->total_frames)
        return 0;
    ++decoder->frame_read_count;
    prev_buf = decoder->active_pkt_buf;
    decoder->active_pkt_buf = OV_INT(OV_U32(prev_buf) + 1) % 2;
    decoder->stream->sync();
    cur_buf = decoder->active_pkt_buf;
    next_header = OV_U32_AT(decoder->pkt_buf[cur_buf], decoder->pkt_off[cur_buf] + decoder->pkt_size[cur_buf]);
    decoder->pkt_size[prev_buf] = next_header >> 14;
    decoder->pkt_audio[prev_buf] = next_header & 16383;
    cur_buf = decoder->active_pkt_buf;
    OV_PTR_AT(unsigned char *, decoder->codec_state, 0) = decoder->pkt_buf[cur_buf] + decoder->pkt_off[cur_buf];
    if (decoder->frame_read_count < decoder->total_frames)
        decoder->pkt_off[prev_buf] = decoder->stream->read_async(decoder->pkt_buf[prev_buf], decoder->pkt_size[prev_buf] + 4);
    for (ring_idx = 0; ring_idx < 6; ring_idx++) {
        decoder->codec_state[3 + ring_idx] = decoder->planes_y[decoder->decode_ring[ring_idx]];
        decoder->codec_state[9 + ring_idx] = decoder->planes_uv[decoder->decode_ring[ring_idx]];
    }
    decoder->audio_packets_avail = decoder->pkt_audio[decoder->active_pkt_buf] * decoder->audio_channels;
    return 1;
}

#ifdef __cplusplus
}
#endif
