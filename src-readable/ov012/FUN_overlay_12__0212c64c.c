// FUN_overlay_12__0212c64c - readable. matched: src/ov012/FUN_overlay_12__0212c64c.c
/* Write size, color mode, screen base, and char base into main REG_BG3CNT. */
#define OV_SELF_0212C64C
#include "psz_ov012_b.h"

void CityFacB_Hw_SetMainBg3Cnt(unsigned int arg_a, unsigned int arg_b, unsigned int arg_c, unsigned int desc) {
    OvVu16 *reg = OV_REG_BG3CNT_MAIN;
    *reg=(*reg&0x43)|(arg_a<<14)|(arg_b<<7)|(arg_c<<8)|(desc<<2);
}
