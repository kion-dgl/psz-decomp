// FUN_overlay_23__021996c4 - readable. matched: src/ov023/FUN_overlay_23__021996c4.c
/* Start the Booma flinch animation track. */
#define OV_SELF_021996C4
#include "psz_ov023.h"

void EnemyTower_BoomaFlinchEnter(void **self) {
    StageEvent_StartTrack(self[1],0x0,0x4,0x1000,0x0);
}
