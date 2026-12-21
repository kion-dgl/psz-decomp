// FUN_overlay_11__021212b8 - readable. matched: src/ov011/FUN_overlay_11__021212b8.c
/* Advance the animation player's 12-bit fixed-point frame timer by 1.0 frame (0x1000) with 31-bit wrap. */
#define OV_SELF_021212B8
#include "psz_ov011.h"

void CharCreate_AnimStepFrame(OvVu32 *player_words)
{
    player_words[230] += 0x1000u;
    player_words[230] &= 0x7fffffffu;
}
