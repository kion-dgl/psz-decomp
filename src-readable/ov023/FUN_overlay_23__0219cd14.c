// FUN_overlay_23__0219cd14 - readable. matched: src/ov023/FUN_overlay_23__0219cd14.c
/* Start the Mother idle animation track. */
#define OV_SELF_0219CD14
#include "psz_ov023.h"

void EnemyTower_MotherIdleEnter(void **self) {
    StageEvent_StartTrack(self[1],0x0,0x1,0x1000,0x0);
}
