// FUN_overlay_18__0211ee80 - readable. matched: src/ov018/FUN_overlay_18__0211ee80.c
/* Play a character voice preview cue, alternating between two playback channels. */
#define OV_SELF_0211EE80
#include "psz_ov018.h"

void WirelessMenu_CustomizePlayVoice(void *unused_panel, int cue_id)
{
    if (cue_id >= 0) {
        StageAudio_PlayCue(cue_id, g_WirelessMenu_VoiceChannelIdx, 0, 0, -1);
        g_WirelessMenu_VoiceChannelIdx = (g_WirelessMenu_VoiceChannelIdx + 1) % 2;
    }
}
