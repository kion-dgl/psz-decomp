// FUN_overlay_20__02198f10 - readable. matched: src/ov020/FUN_overlay_20__02198f10.c
/* Set both target and current speed immediately on the flight controller. */
#define OV_SELF_02198F10
#include "psz_ov020.h"

void *BossReyburn_FlightSetSpeedImmediate(char *self,unsigned int value) { char *child=*OV_PTR(char **, (self+ 212)); *OV_PTR(unsigned int *, (child+ 36))=value; child=*OV_PTR(char **, (self+ 212)); *OV_PTR(unsigned int *, (child+ 40))=value; return child; }
