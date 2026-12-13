// FUN_overlay_20__02199070 - readable. matched: src/ov020/FUN_overlay_20__02199070.c
/* Overwrite the flight controller's current 3D velocity vector. */
#define OV_SELF_02199070
#include "psz_ov020.h"

void BossReyburn_FlightSetVelocity(char *self,const BossReyburnUVec3 *value) { char *child=*OV_PTR(char **, (self+ 212)); *(BossReyburnUVec3 *)(child+ 12)=*value; }
