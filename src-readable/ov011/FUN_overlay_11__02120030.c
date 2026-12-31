// FUN_overlay_11__02120030 - readable. matched: src/ov011/FUN_overlay_11__02120030.c
/* Select an animation track index, configure looping mode, and rewind the frame timer. */
#define OV_SELF_02120030
#include "psz_ov011.h"

void CharCreate_AnimSetTrack(char *player, int track_idx, int loop_enabled)
{
    if (track_idx >= 0) {
        OV_U32_AT(player, 11172) = 1;
        OV_S32_AT(player, 916) = track_idx;
        OV_U32_AT(player, 11168) = !loop_enabled ? 0u : 2u;
        OV_U32_AT(player, 920) = 0;
    }
}
