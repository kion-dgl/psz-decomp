// FUN_overlay_27__0219a1dc - readable. matched: src/ov027/FUN_overlay_27__0219a1dc.c
/* Handle Mole death callback: queue death state and set lock bit. */
#define OV_SELF_0219A1DC
#include "psz_ov027.h"

void EnemyMakara_MoleAiOnDeath(EnemyMakaraMoleAi *ai)
{
    StageStateMachine_QueueNext(ai, ai->state_death);
    ai->lock_flags |= 1;
}
