// FUN_overlay_23__0219b408 - readable. matched: src/ov023/FUN_overlay_23__0219b408.c
/* Start the Mother ranged-shot track and reset its shot handle. */
#define OV_SELF_0219B408
#include "psz_ov023.h"

void EnemyTower_MotherShotEnter(unsigned int *p) {StageEvent_StartTrack(OV_VPTR(p[1]),0,5,4096,0);p[3]=0;p[5]=g_EnemyTower_ZeroFx;p[6]=g_EnemyTower_InvalidPropHandle;}
