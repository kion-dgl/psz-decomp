// FUN_overlay_16__0211f44c - readable. matched: src/ov016/FUN_overlay_16__0211f44c.c
/* Return the audio packet count stored for the currently active packet buffer. */
#define OV_SELF_0211F44C
#include "psz_ov016.h"

unsigned int MovieDecoder_GetActiveAudioPackets(MovieDecoderAudioPacketView *decoder)
{
    return decoder->pkt_audio_count[decoder->active_pkt_buf];
}
