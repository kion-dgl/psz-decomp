// FUN_overlay_17__0211ea4c - readable. matched: src/ov017/FUN_overlay_17__0211ea4c.c
/* Push the StorySprite 2D transform matrix stack by duplicating the top 56-byte matrix entry. */
#define OV_SELF_0211EA4C
#include "psz_ov017.h"

void StorySprite_PushMtx(unsigned int *sprite)
{
    unsigned int prev_top = sprite[225];

    sprite[225] = prev_top + 56;
    OV17_CALL_CPU_COPY_FAST(OV_VPTR(prev_top), OV_VPTR(sprite[225]), 56);
}
