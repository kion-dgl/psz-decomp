// FUN_overlay_12__0212c72c - readable. matched: src/ov012/FUN_overlay_12__0212c72c.c
/* Write five control bitfields into main REG_BG1CNT while preserving mask 0x43. */
#define OV_SELF_0212C72C
#include "psz_ov012_b.h"

void CityFacB_Hw_SetMainBg1Cnt(unsigned int arg_a, unsigned int arg_b, unsigned int arg_c, unsigned int desc, unsigned int arg_e) {
    OvVu16 *reg = OV012B_REG_BG1CNT_MAIN;
    *reg=(*reg&0x43)|(arg_a<<14)|(arg_b<<7)|(arg_c<<8)|(desc<<2)|(arg_e<<13);
}
