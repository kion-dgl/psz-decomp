// FUN_overlay_20__02199010 - readable. matched: src/ov020/FUN_overlay_20__02199010.c
/* Enable or disable automatic turn-rate banking roll in the flight controller. */
#define OV_SELF_02199010
#include "psz_ov020.h"

void BossReyburn_FlightSetAutoRoll(char *p,int enabled) { if(enabled) { unsigned int *child=*OV_PTR(unsigned int **, (p+ 212)); *child|=4; } else { unsigned int *child=*OV_PTR(unsigned int **, (p+ 212)); *child&=~4U; } }
