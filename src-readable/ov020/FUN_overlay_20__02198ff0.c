// FUN_overlay_20__02198ff0 - readable. matched: src/ov020/FUN_overlay_20__02198ff0.c
/* Enable or disable automatic velocity-aligned pitch tilting in the flight controller. */
#define OV_SELF_02198FF0
#include "psz_ov020.h"

void BossReyburn_FlightSetAutoPitch(char *p,int enabled) { if(enabled) { unsigned int *child=*OV_PTR(unsigned int **, (p+ 212)); *child|=2; } else { unsigned int *child=*OV_PTR(unsigned int **, (p+ 212)); *child&=~2U; } }
