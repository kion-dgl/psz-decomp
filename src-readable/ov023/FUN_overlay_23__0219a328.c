// FUN_overlay_23__0219a328 - readable. matched: src/ov023/FUN_overlay_23__0219a328.c
/* Queue the Mother death state and mark the death transition flag. */
#define OV_SELF_0219A328
#include "psz_ov023.h"

void EnemyTower_MotherAiOnDeath(unsigned int *self) {
    StageStateMachine_QueueNext(self,self[14]);
    self[11]|=1;
}
