// FUN_overlay_20__02198f08 - readable. matched: src/ov020/FUN_overlay_20__02198f08.c
/* Set the target cruise speed on the flight controller. */
#define OV_SELF_02198F08
#include "psz_ov020.h"

void *BossReyburn_FlightSetTargetSpeed(char *self,unsigned int value) { char *child=*OV_PTR(char **, (self+ 212)); *OV_PTR(unsigned int *, (child+36))=value; return child; }
