// FUN_overlay_20__02199068 - readable. matched: src/ov020/FUN_overlay_20__02199068.c
/* Return a pointer to the flight controller's current 3D velocity vector. */
#define OV_SELF_02199068
#include "psz_ov020.h"

void *BossReyburn_FlightGetVelocityPtr(void **p) {return (char *)p[53]+12;}
