// FUN_overlay_18__0211fe5c - readable. matched: src/ov018/FUN_overlay_18__0211fe5c.c
/* Linearly interpolate two RGB555 colors using an integer numerator/denominator fraction. */
#define OV_SELF_0211FE5C
#include "psz_ov018.h"

unsigned short WirelessMenu_AnimLerpRgb555(void *unused_player, int from_rgb, int to_rgb,
                                           int numer, int denom)
{
    int src_r = from_rgb & 31, src_g = (from_rgb & 992) >> 5, src_b = (from_rgb & 31744) >> 10;
    int dst_r = to_rgb & 31, dst_g = (to_rgb & 992) >> 5, dst_b = (to_rgb & 31744) >> 10;
    if (src_r != dst_r)
        src_r += OV_INT(OV_U32(dst_r - src_r) * OV_U32(numer)) / denom;
    if (src_g != dst_g)
        src_g += OV_INT(OV_U32(dst_g - src_g) * OV_U32(numer)) / denom;
    if (src_b != dst_b)
        src_b += OV_INT(OV_U32(dst_b - src_b) * OV_U32(numer)) / denom;
    return OV_U16(OV_U32(src_r) | (OV_U32(src_g) << 5) | (OV_U32(src_b) << 10));
}
