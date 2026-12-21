// FUN_overlay_12__0212d82c - readable. matched: src/ov012/FUN_overlay_12__0212d82c.c
/* Set bit 15 (display swap) of hardware REG_POWCNT1. */
#define OV_SELF_0212D82C
#include "psz_ov012_b.h"

void CityFacB_Hw_SetMainScreenSwap(unsigned int value) {
    OvVu16 *reg = OV_REG_POWCNT1;
    *reg=(*reg&0xffff7fffU)|(value<<15);
}
