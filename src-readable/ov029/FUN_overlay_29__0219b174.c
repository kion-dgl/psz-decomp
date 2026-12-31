// FUN_overlay_29__0219b174 - readable. matched: src/ov029/FUN_overlay_29__0219b174.c
/* Transition Arkzein AI to the death state and set the AI lock flag. */
#define OV_SELF_0219B174
#include "psz_ov029.h"

void EnemyArca_ArkzeinAiOnDeath(EnemyArcaArkzeinAi *ai)
{
    StageStateMachine_QueueNext(ai, ai->state_death);
    ai->lock_flags |= 1u;
}
