// FUN_overlay_23__021989d8 - readable. matched: src/ov023/FUN_overlay_23__021989d8.c
/* Start the Rappy flinch animation track. */
#define OV_SELF_021989D8
#include "psz_ov023.h"

void EnemyTower_RappyFlinchEnter(void **self) {
    StageEvent_StartTrack(self[1],0x0,0x5,0x1000,0x0);
}
