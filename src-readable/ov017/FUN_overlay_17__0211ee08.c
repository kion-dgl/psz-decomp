// FUN_overlay_17__0211ee08 - readable. matched: src/ov017/FUN_overlay_17__0211ee08.c
/* Linearly interpolate two RGB555 vertex colors using the fraction elapsed_fx / span_fx. */
#define OV_SELF_0211EE08
#include "psz_ov017.h"

unsigned short StorySprite_LerpRgb555(
    void *sprite,
    int src_color,
    int dst_color,
    int elapsed_fx,
    int span_fx)
{
    int src_r = src_color & 31;
    int src_g = (src_color & 992) >> 5;
    int src_b = (src_color & 31744) >> 10;
    int dst_r = dst_color & 31;
    int dst_g = (dst_color & 992) >> 5;
    int dst_b = (dst_color & 31744) >> 10;

    if (src_r != dst_r)
        src_r += OV_S32(OV_U32(dst_r - src_r) * OV_U32(elapsed_fx)) / span_fx;
    if (src_g != dst_g)
        src_g += OV_S32(OV_U32(dst_g - src_g) * OV_U32(elapsed_fx)) / span_fx;
    if (src_b != dst_b)
        src_b += OV_S32(OV_U32(dst_b - src_b) * OV_U32(elapsed_fx)) / span_fx;
    return OV_U16(OV_U32(src_r) | (OV_U32(src_g) << 5) | (OV_U32(src_b) << 10));
}
