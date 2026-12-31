// FUN_overlay_20__0219cd68 - readable. matched: src/ov020/FUN_overlay_20__0219cd68.c
/* Wait for the landing spline to finish, then begin final touchdown. */
#define OV_SELF_0219CD68
#include "psz_ov020.h"

void BossReyburn_LandingWaitSpline(unsigned int *p) { if(!BossReyburn_FlightHasSplinePath(OV_VPTR(p[1]))) { BossReyburn_LandingBeginTouchdown(p); p[3]=1; } }
