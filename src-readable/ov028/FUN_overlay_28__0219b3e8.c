// FUN_overlay_28__0219b3e8 - readable. matched: src/ov028/FUN_overlay_28__0219b3e8.c
/* Handle Izmaela death by queuing the death state and flagging the AI dead. */
#define OV_SELF_0219B3E8
#include "psz_ov028.h"

void EnemyParu_IzmaelaAiOnDeath(EnemyParuIzmaelaAi *ai)
{
    StageStateMachine_QueueNext(ai, ai->state_death);
    ai->ai_flags |= 1;
}
