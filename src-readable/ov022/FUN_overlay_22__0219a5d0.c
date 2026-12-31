// FUN_overlay_22__0219a5d0 - readable. matched: src/ov022/FUN_overlay_22__0219a5d0.c
/* Map a clamped [0, 4096] fx32 parameter through a smooth half-cosine curve. */
#define OV_SELF_0219A5D0
#include "psz_ov022.h"

int BossMech_CosineEaseFx(int value)
{
    unsigned short phase;
    if(value<0)value=0;
    else if(value>4096)value=4096;
    phase=(value*32768)/4096-16384;
    return (g_SinCosTableData[2*(phase>>4)]+4096)/2;
}
