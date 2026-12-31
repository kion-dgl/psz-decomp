// FUN_overlay_20__0219a7c4 - readable. matched: src/ov020/FUN_overlay_20__0219a7c4.c
/* Store the squared minimum distance threshold and set its active bit. */
#define OV_SELF_0219A7C4
#include "psz_ov020.h"

void BossReyburn_RangeQuerySetMinDist(unsigned int *p,int value) {p[1]=(unsigned int)(((long long)value*value+2048)>>12);p[7]|=1;}
