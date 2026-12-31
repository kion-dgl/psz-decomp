// FUN_overlay_18__0211fa28 - readable. matched: src/ov018/FUN_overlay_18__0211fa28.c
/* Select a clip within the active animation scene and set one-shot or looping playback. */
#define OV_SELF_0211FA28
#include "psz_ov018.h"

void WirelessMenu_AnimSelectClip(unsigned int *player, int clip_idx, int loop_enabled)
{
    if (clip_idx >= 0) {
        player[2793] = 1;
        player[229] = clip_idx;
        player[2792] = !loop_enabled ? 0 : 2;
        player[230] = 0;
    }
}
