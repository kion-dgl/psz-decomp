// FUN_overlay_16__02120404 - readable. matched: src/ov016/FUN_overlay_16__02120404.c
/* Tick movie playback: decode video and PCM audio chunks, sync ring buffers, and present or drop frames. */
#define OV_SELF_02120404
#define OV16_THUMB_CALLS_ARM
#define OV16_DECODE_AUDIO_2ARGS
#include "psz_ov016.h"

void MoviePlayer_Tick(unsigned char *player)
{
    unsigned long long pkt_count, written_chunks, played_chunks;
    int pkt_idx;
    unsigned int ring_chunks;
    if (!MovieDecoder_BeginFrame(OV_VPTR_AT(player, 1096)))
        return;
    MovieDecoder_DecodeVideoFrame(OV_VPTR_AT(player, 1096));
    ++OV_U32_AT(player, 1208);
    if (MovieDecoder_GetAudioSampleRate(OV_VPTR_AT(player, 1096))) {
        pkt_count = MovieDecoder_GetPendingAudioPackets(OV_VPTR_AT(player, 1096));
        for (pkt_idx = 0; pkt_idx < pkt_count; pkt_idx++) {
            if (OV_S32_AT(player, 1176)) {
                written_chunks = OV_U64_AT(player, 0);
                played_chunks = OV16_VU64_AT(player, 1216);
                if (played_chunks >= written_chunks) {
                    if (!OV_S32_AT(player, 1180))
                        OV_S32_AT(player, 1180) = 1;
                } else {
                    ring_chunks = OV_U32_AT(player, 12);
                    while (OV_U64(ring_chunks) - (written_chunks - OV16_VU64_AT(player, 1216)) == 0) {}
                }
            }
            switch (OV_S32_AT(player, 1172)) {
            case 2:
                MovieDecoder_DecodeAudioPacket(OV_VPTR_AT(player, 1096), OV_PTR_AT(unsigned char *, player, 20) + (OV_U32_AT(player, 8) << 1));
                MovieDecoder_DecodeAudioPacket(OV_VPTR_AT(player, 1096), OV_PTR_AT(unsigned char *, player, 24) + (OV_U32_AT(player, 8) << 1));
                DC_StoreRange(OV_PTR_AT(unsigned char *, player, 20) + (OV_U32_AT(player, 8) << 1), OV_U32_AT(player, 1184) << 1);
                DC_StoreRange(OV_PTR_AT(unsigned char *, player, 24) + (OV_U32_AT(player, 8) << 1), OV_U32_AT(player, 1184) << 1);
                break;
            case 1:
                MovieDecoder_DecodeAudioPacket(OV_VPTR_AT(player, 1096), OV_PTR_AT(unsigned char *, player, 16) + (OV_U32_AT(player, 8) << 1));
                DC_StoreRange(OV_PTR_AT(unsigned char *, player, 16) + (OV_U32_AT(player, 8) << 1), OV_U32_AT(player, 1184) << 1);
                break;
            }
            OV_U32_AT(player, 8) += OV_U32_AT(player, 1184);
            if (OV_U32_AT(player, 8) == OV_U32_AT(player, 12) * OV_U32_AT(player, 1184))
                OV_U32_AT(player, 8) = 0;
            ++OV_U64_AT(player, 0);
        }
        if (!OV_S32_AT(player, 1176) && OV_U32_AT(player, 1208) >= OV_U32_AT(player, 1204)) {
            unsigned int sample_rate = MovieDecoder_GetAudioSampleRate(OV_VPTR_AT(player, 1096));
            MoviePlayer_StartAudio(player, sample_rate, OV_U32_AT(player, 1184));
            OV_S32_AT(player, 1176) = 1;
        }
    }
    if (OV_U32_AT(player, 1208) >= OV_U32_AT(player, 1204) || !MovieDecoder_GetAudioSampleRate(OV_VPTR_AT(player, 1096))) {
        if (OV_INT(OV_U32_AT(player, 0) - OV_U32(OV16_VU64_AT(player, 1216))) <= OV_INT(OV_U32_AT(player, 1188) * 3)
            && !OV_S32_AT(player, 1200) && MovieDecoder_GetAudioSampleRate(OV_VPTR_AT(player, 1096))) {
            MovieDecoder_SkipVideoFrame(OV_VPTR_AT(player, 1096));
            OV_S32_AT(player, 1200) = 1;
        } else {
            MoviePlayer_PresentFrame(player, OV_VPTR_AT(player, 1096));
            OV_S32_AT(player, 1200) = 0;
        }
    }
    ++OV_U32_AT(player, 1192);
}
