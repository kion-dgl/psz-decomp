// FUN_overlay_28__0219a4c8 - readable. matched: src/ov028/FUN_overlay_28__0219a4c8.c
/* Handle a damage hit on Bolix, queueing flinch or uncurling if still in armored mode. */
#define OV_SELF_0219A4C8
#include "psz_ov028.h"

void EnemyParu_BolixAiOnHit(EnemyParuBolixAi *ai, unsigned int hit_info, unsigned int attacker, int hit_event)
{
    EnemyParuBolixActor *actor;
    if (hit_event != ENEMY_PARU_HANDLE_NONE)
        StageStateMachine_QueueNext(ai, ai->state_flinch);
    actor = OV_PTR(EnemyParuBolixActor *, ai->actor);
    if (actor->armored_mode == 1)
        StageStateMachine_QueueNext(ai, ai->state_uncurl);
}
