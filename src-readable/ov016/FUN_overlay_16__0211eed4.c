// FUN_overlay_16__0211eed4 - readable. matched: src/ov016/FUN_overlay_16__0211eed4.c
/* Finish and destroy the attached stream and release all decoder plane, packet, and audio buffers. */
#define OV_SELF_0211EED4
#define OV16_ARM_CALLS_THUMB
#include "psz_ov016.h"

void MovieDecoder_Cleanup(MovieDecoderCleanupView *decoder)
{
    int slot_idx;
    MovieStream *file_stream = decoder->stream;
    if (file_stream) {
        file_stream->vtable->finish(file_stream);
        file_stream = decoder->stream;
        if (file_stream)
            file_stream->vtable->destroy(file_stream);
    }
    MoviePlayer_FreeAligned(decoder->codec_state);
    if (decoder->planes_y) {
        for (slot_idx = 0; slot_idx < decoder->ring_capacity; slot_idx++)
            MoviePlayer_FreeAligned(decoder->planes_y[slot_idx]);
        MoviePlayer_FreeAligned(decoder->planes_y);
    }
    if (decoder->planes_uv) {
        for (slot_idx = 0; slot_idx < decoder->ring_capacity; slot_idx++)
            MoviePlayer_FreeAligned(decoder->planes_uv[slot_idx]);
        MoviePlayer_FreeAligned(decoder->planes_uv);
    }
    if (decoder->frame_flags)
        MoviePlayer_FreeAligned(decoder->frame_flags);
    if (decoder->filter_y)
        MoviePlayer_FreeAligned(decoder->filter_y);
    if (decoder->filter_uv)
        MoviePlayer_FreeAligned(decoder->filter_uv);
    for (slot_idx = 0; slot_idx < 2; slot_idx++) {
        if (decoder->pkt_buf[slot_idx])
            MoviePlayer_FreeAligned(decoder->pkt_buf[slot_idx]);
        decoder->pkt_buf[slot_idx] = 0;
    }
    if (decoder->keyframe_table)
        MoviePlayer_FreeAligned(decoder->keyframe_table);
    if (decoder->audio_channels)
        MoviePlayer_FreeAligned(decoder->audio_channels);
    decoder->stream = 0;
    decoder->planes_y = 0;
    decoder->planes_uv = 0;
    decoder->filter_y = 0;
    decoder->filter_uv = 0;
    decoder->frame_flags = 0;
    decoder->audio_channels = 0;
    decoder->keyframe_table = 0;
}
