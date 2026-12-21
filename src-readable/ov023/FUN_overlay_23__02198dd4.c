// FUN_overlay_23__02198dd4 - readable. matched: src/ov023/FUN_overlay_23__02198dd4.c
/* Return to Rappy idle roaming once the alert track finishes. */
#define OV_SELF_02198DD4
#include "psz_ov023.h"

void EnemyTower_RappyRoamTickAlert(void **p) { if(StageEvent_IsTrackEmpty(p[1],0))EnemyTower_RappyRoamStartIdle(p); }
