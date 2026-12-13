// FUN_overlay_18__0211faa0 - readable. matched: src/ov018/FUN_overlay_18__0211faa0.c
/* Push a duplicate of the current 2D affine matrix stack top. */
#define OV_SELF_0211FAA0
#include "psz_ov018.h"

void WirelessMenu_AnimPushMatrix(unsigned int *player)
{
    unsigned int prev_top = player[225];
    player[225] = prev_top + 56;
    OV018_CALL_COPY_FAST(OV_VPTR(prev_top), OV_VPTR(player[225]), 56);
}
