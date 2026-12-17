// FUN_overlay_16__0211e930 - readable. matched: src/ov016/FUN_overlay_16__0211e930.c
/* Parse a MODS N2/N3 header, allocate Y/UV rings, packet buffers, and audio contexts, and prime frame 0. */
#define OV_SELF_0211E930
#define OV16_ARM_CALLS_THUMB
#include "psz_ov016.h"

#ifdef __cplusplus
extern "C" {
#endif

int MovieDecoder_InitFromStream(MovieDecoderInitLayout *decoder, MovieStreamReadIface *file_stream, ov_u32 ring_count)
{
    signed char chunk_tag[2];
    ov_u16 chunk_words;
    ov_u32 first_header;
    decoder->stream = file_stream;
    decoder->stream_start_pos = file_stream->position;
    if (!decoder->stream->read(decoder->magic, 48))
        return 0;
    if (decoder->magic[0] != 'M' || decoder->magic[1] != 'O' || decoder->magic[2] != 'D' || decoder->magic[3] != 'S'
        || decoder->magic[4] != 'N' || (decoder->magic[5] != '2' && decoder->magic[5] != '3') || decoder->version != 10)
        return 0;
    if (decoder->magic[4] == 'N' && decoder->magic[5] == '3') {
        do {
            if (!decoder->stream->read(chunk_tag, 2))
                return 0;
            if (!decoder->stream->read(&chunk_words, 2))
                return 0;
            if (!decoder->stream->seek((OV_U32(chunk_words) << 2) + decoder->stream->position))
                return 0;
        } while (chunk_tag[0] != 'H' || chunk_tag[1] != 'E');
    }
    if (decoder->audio_type && decoder->audio_type != 1 && decoder->audio_type != 2)
        return 0;
    decoder->codec_state = OV_CPTR(MoviePlayer_AllocAligned(0x454));
    AT1_MI_CpuFillFast(0, decoder->codec_state, 0x454);
    decoder->decode_fn = MovieFastMem_AcquireDecoderCode();
    OV_VPTR_AT(decoder->codec_state, 60) = MovieFastMem_AcquireCodecLut();
    OV_U32_AT(decoder->codec_state, 64) = OV_U32(g_MovieDecoder_CodecTableA);
    OV_PTR_AT(char *, decoder->codec_state, 68) = OV_CPTR(MovieFastMem_AcquireFilterLut()) + 64;
    decoder->blit_width = decoder->width;
    decoder->blit_height = decoder->height;
    decoder->yuv_lut = MovieFastMem_AcquireYuvLut();
    OV_U32_AT(decoder->codec_state, 4) = decoder->width;
    OV_U32_AT(decoder->codec_state, 8) = decoder->height;
    if (decoder->width > 256)
        return 0;
    if (ring_count < 6)
        return 0;
    decoder->ring_capacity = ring_count;
    decoder->planes_y = OV_PTR(void **, MoviePlayer_AllocAligned(ring_count * 4));
    if (!decoder->planes_y)
        return 0;
    decoder->planes_uv = OV_PTR(void **, MoviePlayer_AllocAligned(decoder->ring_capacity * 4));
    if (!decoder->planes_uv)
        return 0;
    for (ov_u32 plane_idx = 0; plane_idx < decoder->ring_capacity; plane_idx++) {
        decoder->planes_y[plane_idx] = MoviePlayer_AllocAligned(decoder->height << 8);
        if (!decoder->planes_y[plane_idx])
            return 0;
        decoder->planes_uv[plane_idx] = MoviePlayer_AllocAligned((decoder->height >> 1) << 8);
        if (!decoder->planes_uv[plane_idx])
            return 0;
        AT1_MI_CpuFillFast(0, decoder->planes_y[plane_idx], decoder->height << 8);
        AT1_MI_CpuFill8(decoder->planes_uv[plane_idx], 128, (decoder->height >> 1) << 8);
    }
    decoder->frame_flags = MoviePlayer_AllocAligned(decoder->ring_capacity * 4);
    if (!decoder->frame_flags)
        return 0;
    decoder->frame_read_count = 0;
    decoder->decode_ring[0] = 0;
    for (int ring_idx = 1; ring_idx < 6; ring_idx++)
        decoder->decode_ring[ring_idx] = decoder->ring_capacity - ring_idx;
    decoder->display_ring_idx = 0;
    decoder->frames_decoded = 0;
    decoder->frames_displayed = 0;
    for (int buf_idx = 0; buf_idx < 2; buf_idx++) {
        decoder->pkt_buf[buf_idx] = MoviePlayer_AllocAligned(decoder->max_frame + 1024);
        if (!decoder->pkt_buf[buf_idx])
            return 0;
    }
    if (decoder->audio_type) {
        decoder->audio = OV_PTR(MovieAudioChannel *, MoviePlayer_AllocAligned(OV_U32(decoder->audio_channels) * 0x14f8));
        if (!decoder->audio)
            return 0;
        AT1_MI_CpuFillFast(0, decoder->audio, OV_U32(decoder->audio_channels) * 0x14f8);
    }
    ov_u32 saved_pos = decoder->stream->position;
    decoder->stream->seek(decoder->keyframe_table_off + decoder->stream_start_pos);
    decoder->keyframe_table = MoviePlayer_AllocAligned(decoder->keyframe_count * 8);
    if (!decoder->stream->read(decoder->keyframe_table, decoder->keyframe_count * 8))
        return 0;
    decoder->stream->seek(saved_pos);
    if (decoder->audio_type == 1) {
        int ch_idx;
        ov_u32 saved_audio_pos = decoder->stream->position;
        decoder->stream->seek(decoder->audio_table_off + decoder->stream_start_pos);
        for (ch_idx = 0; ch_idx < decoder->audio_channels; ch_idx++) {
            if (!decoder->stream->read(decoder->audio[ch_idx].codec1_table, 0xc34))
                return 0;
            decoder->audio[ch_idx].codec1_mode = 2;
        }
        decoder->stream->seek(saved_audio_pos);
    } else if (decoder->audio_type == 2) {
        for (int ch_idx = 0; ch_idx < decoder->audio_channels; ch_idx++)
            decoder->audio[ch_idx].codec2_mode = 2;
    }
    decoder->stream->read(&first_header, 4);
    decoder->pkt_size_0 = first_header >> 14;
    decoder->pkt_audio_0 = first_header & 0x3fff;
    decoder->pkt_off_0 = 0;
    decoder->stream->read(decoder->pkt_buf[0], decoder->pkt_size_0 + 4);
    decoder->active_pkt_buf = 1;
    return 1;
}

#ifdef __cplusplus
}
#endif
