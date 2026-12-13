// FUN_overlay_17__0211edc0 - readable. matched: src/ov017/FUN_overlay_17__0211edc0.c
/* Component-wise multiply two packed RGBA8888 colors, normalizing each byte channel by 256. */
#define OV_SELF_0211EDC0
#include "psz_ov017.h"

unsigned int StorySprite_MulRgba8888(void *sprite, unsigned int lhs_color, unsigned int rhs_color)
{
    unsigned int ch0 = (OV_U32(OV_U8(lhs_color)) * OV_U8(rhs_color)) >> 8;
    unsigned int ch1 = (OV_U8(lhs_color >> 8) * OV_U8(rhs_color >> 8)) & ~255U;
    unsigned int ch3 = ((lhs_color >> 24) * (rhs_color >> 24)) >> 8;
    unsigned int ch2 = (OV_U32(OV_U8(lhs_color >> 16)) * OV_U8(rhs_color >> 16)) >> 8;

    return (ch3 << 24) | (ch2 << 16) | ch1 | ch0;
}
