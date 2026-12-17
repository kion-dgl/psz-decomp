// FUN_overlay_20__02198fc0 - readable. matched: src/ov020/FUN_overlay_20__02198fc0.c
/* Enable or disable automatic velocity-aligned yaw steering in the flight controller. */
#define OV_SELF_02198FC0
#include "psz_ov020.h"

void BossReyburn_FlightSetAutoYaw(char *p,int enabled) { if(enabled) { unsigned int *child=*OV_PTR(unsigned int **, (p+ 212)); *child|=1; } else { unsigned int *child=*OV_PTR(unsigned int **, (p+ 212)); *child&=~1U; } }
