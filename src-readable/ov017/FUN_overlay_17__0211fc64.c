// FUN_overlay_17__0211fc64 - readable. matched: src/ov017/FUN_overlay_17__0211fc64.c
/* Advance a StorySprite's fixed-point 20.12 animation frame counter by 1.0 and mask off the sign bit. */
#define OV_SELF_0211FC64
#include "psz_ov017.h"

void StorySprite_AdvanceFrame(OvVu32 *sprite)
{
    sprite[230] += 0x1000;
    sprite[230] &= 0x7fffffff;
}
