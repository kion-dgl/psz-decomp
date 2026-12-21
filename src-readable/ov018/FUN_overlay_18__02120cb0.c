// FUN_overlay_18__02120cb0 - readable. matched: src/ov018/FUN_overlay_18__02120cb0.c
/* Advance the animation player's fixed-point frame timer by 1.0 frame with 31-bit wrap. */
#define OV_SELF_02120CB0
#include "psz_ov018.h"

void WirelessMenu_AnimAdvanceFrame(OvVu32 *player_words)
{
    player_words[230] += 0x1000;
    player_words[230] &= 0x7fffffff;
}
