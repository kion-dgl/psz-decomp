// FUN_overlay_20__02198f7c - readable. matched: src/ov020/FUN_overlay_20__02198f7c.c
/* Set the world-space offset vector applied to sampled spline positions. */
#define OV_SELF_02198F7C
#include "psz_ov020.h"

void BossReyburn_FlightSetPathOffset(char *self,const BossReyburnUVec3 *value) { char *child=*OV_PTR(char **, (self+ 212)); *(BossReyburnUVec3 *)(child+ 64)=*value; }
