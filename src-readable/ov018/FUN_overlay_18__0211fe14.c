// FUN_overlay_18__0211fe14 - readable. matched: src/ov018/FUN_overlay_18__0211fe14.c
/* Component-wise modulate two packed 8-bit-per-channel RGBA colors. */
#define OV_SELF_0211FE14
#include "psz_ov018.h"

unsigned int WirelessMenu_AnimMulRgba(void *unused_player, unsigned int lhs, unsigned int rhs)
{
    unsigned int ch0 = (OV_U32(OV_U8(lhs)) * OV_U8(rhs)) >> 8;
    unsigned int ch1 = (OV_U8(lhs >> 8) * OV_U8(rhs >> 8)) & ~255u;
    unsigned int ch3 = ((lhs >> 24) * (rhs >> 24)) >> 8;
    unsigned int ch2 = (OV_U32(OV_U8(lhs >> 16)) * OV_U8(rhs >> 16)) >> 8;
    return (ch3 << 24) | (ch2 << 16) | ch1 | ch0;
}
