// FUN_overlay_12__0212c670 - readable. matched: src/ov012/FUN_overlay_12__0212c670.c
/* Write size, color mode, screen base, and char base into sub REG_BG3CNT. */
#define OV_SELF_0212C670
#include "psz_ov012_b.h"

void CityFacB_Hw_SetSubBg3Cnt(unsigned int arg_a, unsigned int arg_b, unsigned int arg_c, unsigned int desc) {
    OvVu16 *reg = OV012B_REG_BG3CNT_SUB;
    *reg=(*reg&0x43)|(arg_a<<14)|(arg_b<<7)|(arg_c<<8)|(desc<<2);
}
