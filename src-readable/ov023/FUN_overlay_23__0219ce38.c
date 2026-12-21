// FUN_overlay_23__0219ce38 - readable. matched: src/ov023/FUN_overlay_23__0219ce38.c
/* Start the Mother flinch animation track. */
#define OV_SELF_0219CE38
#include "psz_ov023.h"

void EnemyTower_MotherFlinchEnter(void **self) {
    StageEvent_StartTrack(self[1],0x0,0x2,0x1000,0x0);
}
