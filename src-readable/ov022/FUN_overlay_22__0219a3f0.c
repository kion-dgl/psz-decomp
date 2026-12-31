// FUN_overlay_22__0219a3f0 - readable. matched: src/ov022/FUN_overlay_22__0219a3f0.c
/* Interpolate between two 16-bit angles by an fx32 fraction (0..4096). */
#define OV_SELF_0219A3F0
#include "psz_ov022.h"

unsigned short BossMech_AngleLerpFx(unsigned short a,unsigned short b,int fraction)
{
    int delta=(short)(b-a);
    return a+(delta*fraction)/4096;
}
