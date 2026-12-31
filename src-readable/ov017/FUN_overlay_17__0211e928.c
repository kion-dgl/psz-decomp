// FUN_overlay_17__0211e928 - readable. matched: src/ov017/FUN_overlay_17__0211e928.c
/* Select a non-negative animation track on a StorySprite, set loop mode, and reset frame time. */
#define OV_SELF_0211E928
#include "psz_ov017.h"

void StorySprite_SetAnimTrack(unsigned int *sprite, int track_idx, int loop_flag)
{
    if (track_idx >= 0) {
        sprite[2793] = 1;
        sprite[229] = track_idx;
        sprite[2792] = !loop_flag ? 0 : 2;
        sprite[230] = 0;
    }
}
