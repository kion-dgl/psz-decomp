// FUN_overlay_11__02120464 - readable. matched: src/ov011/FUN_overlay_11__02120464.c
/* Linearly interpolate two RGB555 colors by fraction (num / den). */
#define OV_SELF_02120464
#include "psz_ov011.h"

unsigned short CharCreate_AnimLerpRgb555(void *player_unused, int from_rgb, int to_rgb, int num, int den)
{
    int red = from_rgb & 31;
    int green = (from_rgb & 992) >> 5;
    int blue = (from_rgb & 31744) >> 10;
    int dst_r = to_rgb & 31;
    int dst_g = (to_rgb & 992) >> 5;
    int dst_b = (to_rgb & 31744) >> 10;

    if (red != dst_r)
        red += OV_S32(OV_U32(dst_r - red) * OV_U32(num)) / den;
    if (green != dst_g)
        green += OV_S32(OV_U32(dst_g - green) * OV_U32(num)) / den;
    if (blue != dst_b)
        blue += OV_S32(OV_U32(dst_b - blue) * OV_U32(num)) / den;
    return OV_U16(OV_U32(red) | (OV_U32(green) << 5) | (OV_U32(blue) << 10));
}
