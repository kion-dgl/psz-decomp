// FUN_overlay_20__0219cd84 - readable. matched: src/ov020/FUN_overlay_20__0219cd84.c
/* Disable flight auto-orientation flags and switch to touchdown sub-phase. */
#define OV_SELF_0219CD84
#include "psz_ov020.h"

void BossReyburn_LandingBeginTouchdown(unsigned int *p) {void *c=OV_VPTR(p[1]);BossReyburn_FlightSetAutoYaw(c,0);BossReyburn_FlightSetAutoPitch(c,0);BossReyburn_FlightSetAutoRoll(c,0);BossReyburn_SetAirborneFlag(c,0);p[4]=g_BossReyburn_ZeroFx;p[5]=0;}
