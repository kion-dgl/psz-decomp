// FUN_overlay_12__02120870 - readable. matched: src/ov012/FUN_overlay_12__02120870.c
/* Update main-screen BG1CNT register bitfields while preserving mask 0x43. */
#define OV_SELF_02120870
#include "psz_ov012_a.h"

void CityFacA_SetMainBg1Control(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e) {OvVu16 *reg=OV012A_REG_BG1CNT_MAIN_PTR;*reg=(*reg&0x43)|(a<<14)|(b<<7)|(c<<8)|(d<<2)|(e<<13);}
