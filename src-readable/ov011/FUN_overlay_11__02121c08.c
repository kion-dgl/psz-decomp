// FUN_overlay_11__02121c08 - readable. matched: src/ov011/FUN_overlay_11__02121c08.c
/* Play a character voice preview cue, alternating between two voice audio channels. */
#define OV_SELF_02121C08
#include "psz_ov011.h"

void CharCreate_CustomizePlayVoicePreview(void *panel_unused, int cue_id)
{
    if (cue_id >= 0) {
        StageAudio_PlayCue(cue_id, g_CharCreate_VoiceChannelIdx, 0, 0, -1);
        g_CharCreate_VoiceChannelIdx = (g_CharCreate_VoiceChannelIdx + 1) % 2;
    }
}
