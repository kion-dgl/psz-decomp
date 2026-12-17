// FUN_overlay_23__02199368 - readable. matched: src/ov023/FUN_overlay_23__02199368.c
/* Queue the Booma death state and mark the death transition flag. */
#define OV_SELF_02199368
#include "psz_ov023.h"

void EnemyTower_BoomaAiOnDeath(unsigned int *self) {
    StageStateMachine_QueueNext(self,self[18]);
    self[11]|=1;
}
