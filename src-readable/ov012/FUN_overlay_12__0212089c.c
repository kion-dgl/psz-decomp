// FUN_overlay_12__0212089c - readable. matched: src/ov012/FUN_overlay_12__0212089c.c
/* Update sub-screen BG3CNT register bitfields while preserving mask 0x43. */
#define OV_SELF_0212089C
#include "psz_ov012_a.h"

void CityFacA_SetSubBg3Control(unsigned int a, unsigned int b, unsigned int c, unsigned int d) {OvVu16 *reg=OV012A_REG_BG3CNT_SUB_PTR;*reg=(*reg&0x43)|(a<<14)|(b<<7)|(c<<8)|(d<<2);}
