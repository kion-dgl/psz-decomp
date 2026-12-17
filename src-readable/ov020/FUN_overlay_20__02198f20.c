// FUN_overlay_20__02198f20 - readable. matched: src/ov020/FUN_overlay_20__02198f20.c
/* Set the acceleration rate on the flight controller. */
#define OV_SELF_02198F20
#include "psz_ov020.h"

void *BossReyburn_FlightSetAccel(char *self,unsigned int value) { char *child=*OV_PTR(char **, (self+ 212)); *OV_PTR(unsigned int *, (child+44))=value; return child; }
