// FUN_overlay_28__0219a4f0 - readable. matched: src/ov028/FUN_overlay_28__0219a4f0.c
/* Handle Bolix death by queuing the death state and flagging the AI dead. */
#define OV_SELF_0219A4F0
#include "psz_ov028.h"

void EnemyParu_BolixAiOnDeath(EnemyParuBolixAi *ai)
{
    StageStateMachine_QueueNext(ai, ai->state_death);
    ai->ai_flags |= 1;
}
