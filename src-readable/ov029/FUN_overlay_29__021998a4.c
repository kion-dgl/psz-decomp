// FUN_overlay_29__021998a4 - readable. matched: src/ov029/FUN_overlay_29__021998a4.c
/* Transition Korse AI to death state and broadcast leader-down panic order. */
#define OV_SELF_021998A4
#include "psz_ov029.h"

void EnemyArca_KorseAiOnDeath(EnemyArcaKorseAi *ai)
{
    StageStateMachine_QueueNext(ai, ai->state_death);
    ai->lock_flags |= 1u;
    EnemyArca_KorseAiBroadcastOrder(ai, 5);
}
