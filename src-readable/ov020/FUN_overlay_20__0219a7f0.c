// FUN_overlay_20__0219a7f0 - readable. matched: src/ov020/FUN_overlay_20__0219a7f0.c
/* Store the squared maximum distance threshold and set its active bit. */
#define OV_SELF_0219A7F0
#include "psz_ov020.h"

void BossReyburn_RangeQuerySetMaxDist(unsigned int *p,int value) {p[2]=(unsigned int)(((long long)value*value+2048)>>12);p[7]|=2;}
