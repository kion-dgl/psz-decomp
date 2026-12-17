// FUN_overlay_23__0219cd40 - readable. matched: src/ov023/FUN_overlay_23__0219cd40.c
/* Start the Mother aura-burst track and clear its effect handle. */
#define OV_SELF_0219CD40
#include "psz_ov023.h"

void EnemyTower_MotherBurstEnter(unsigned int *p) { StageEvent_StartTrack(OV_VPTR(p[1]),0,12,0x1000,0); p[3]=g_EnemyTower_InvalidPropHandle; }
