// FUN_overlay_11__0212041c - readable. matched: src/ov011/FUN_overlay_11__0212041c.c
/* Multiply two packed 8-bit-per-channel RGBA colors component-wise. */
#define OV_SELF_0212041C
#include "psz_ov011.h"

unsigned int CharCreate_AnimMulRgba(void *player_unused, unsigned int color_a, unsigned int color_b)
{
    unsigned int ch0 = (OV_U32(OV_U8(color_a)) * OV_U8(color_b)) >> 8;
    unsigned int ch1 = (OV_U8(color_a >> 8) * OV_U8(color_b >> 8)) & ~255u;
    unsigned int ch3 = ((color_a >> 24) * (color_b >> 24)) >> 8;
    unsigned int ch2 = (OV_U32(OV_U8(color_a >> 16)) * OV_U8(color_b >> 16)) >> 8;
    return (ch3 << 24) | (ch2 << 16) | ch1 | ch0;
}
