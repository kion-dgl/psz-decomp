// FUN_overlay_23__02198378 - readable. matched: src/ov023/FUN_overlay_23__02198378.c
/* Queue the Rappy flee/escape state and mark the death transition flag. */
#define OV_SELF_02198378
#include "psz_ov023.h"

void EnemyTower_RappyAiOnDeath(unsigned int *self) {
    StageStateMachine_QueueNext(self,self[18]);
    self[11]|=1;
}
