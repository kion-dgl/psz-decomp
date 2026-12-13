// FUN_overlay_20__0219ae44 - readable. matched: src/ov020/FUN_overlay_20__0219ae44.c
/* Initialize takeoff sub-phase timer and start the liftoff animation. */
#define OV_SELF_0219AE44
#include "psz_ov020.h"

void BossReyburn_TakeoffEnter(unsigned int *p) {p[3]=(OV_PTR(int *, p[1]))[14]>=g_BossReyburn_ZeroFx;BossReyburn_TakeoffBeginLiftoff(p);p[4]=0;}
