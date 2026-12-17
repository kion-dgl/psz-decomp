// FUN_overlay_23__02199354 - readable. matched: src/ov023/FUN_overlay_23__02199354.c
/* Queue the Booma flinch state when hit with a valid attacker handle. */
#define OV_SELF_02199354
#include "psz_ov023.h"

void EnemyTower_BoomaAiOnHit(unsigned int *self,unsigned int unused1,unsigned int unused2,unsigned int value) {
    if(value != ~0U) StageStateMachine_QueueNext(self,self[17]);
}
