// FUN_overlay_12__0211ee60 - readable. matched: src/ov012/FUN_overlay_12__0211ee60.c
/* Fill a contiguous 32-bit word range with a constant source word. */
#define OV_SELF_0211EE60
#include "psz_ov012_a.h"

void CityFacA_FillWordRange(unsigned int *first, unsigned int *last, const unsigned int *value) {int count=((int)((unsigned int)last-(unsigned int)first))/4;while(count>0){*first++=*value;count--;}}
