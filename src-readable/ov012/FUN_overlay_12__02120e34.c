// FUN_overlay_12__02120e34 - readable. matched: src/ov012/FUN_overlay_12__02120e34.c
/* Update main-screen BG1CNT bitfields while preserving mask 0x43. */
#define OV_SELF_02120E34
#include "psz_ov012_a.h"

void CityFacA_HubSetMainBg1Control(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e) {OvVu16 *reg=OV012A_REG_BG1CNT_MAIN_PTR;*reg=(*reg&0x43)|(a<<14)|(b<<7)|(c<<8)|(d<<2)|(e<<13);}
