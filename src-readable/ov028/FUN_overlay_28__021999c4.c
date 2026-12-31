// FUN_overlay_28__021999c4 - readable. matched: src/ov028/FUN_overlay_28__021999c4.c
/* Handle Frunaked death by queuing the death state and flagging the AI dead. */
#define OV_SELF_021999C4
#include "psz_ov028.h"

void EnemyParu_FrunakedAiOnDeath(EnemyParuFrunakedAi *ai)
{
    StageStateMachine_QueueNext(ai, ai->state_death);
    ai->ai_flags |= 1;
}
