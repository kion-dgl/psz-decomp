// FUN_overlay_20__0219b020 - readable. matched: src/ov020/FUN_overlay_20__0219b020.c
/* Wait for the takeoff ascent spline to finish, then transition to climb-out. */
#define OV_SELF_0219B020
#include "psz_ov020.h"

void BossReyburn_TakeoffWaitSpline(unsigned int *p) { if(!BossReyburn_FlightHasSplinePath(OV_VPTR(p[1]))) { BossReyburn_TakeoffBeginClimbOut(p); p[4]=2; } }
