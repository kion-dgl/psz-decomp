// FUN_overlay_28__0219a504 - readable. matched: src/ov028/FUN_overlay_28__0219a504.c
/* Update Bolix armor flag bit and choose uncurl, melee, charge, or idle when ready. */
#define OV_SELF_0219A504
#include "psz_ov028.h"

void EnemyParu_BolixAiThink(EnemyParuBolixAi *ai)
{
    EnemyParuBolixActor *actor = OV_PTR(EnemyParuBolixActor *, ai->actor);
    EnemyParuVec3 to_tgt;

    if (actor->armored_mode == 1)
        StageActor_ClearStateFlagBit3(actor);
    else
        StageActor_SetStateFlagBit3(actor);

    if (OV028_ENUM_BOOL(ai->cur_state == ai->default_state)) {
        if (StageActor_GetDeltaToTarget(actor, ai->target_handle, &to_tgt) == 1) {
            if (EnemyParu_BolixAiInAttackRange(ai, &to_tgt) == 1) {
                if (actor->armored_mode == 1)
                    StageStateMachine_QueueNext(ai, ai->state_uncurl);
                else
                    StageStateMachine_QueueNext(ai, ai->state_melee);
            } else if (EnemyParu_BolixAiShouldCharge(ai, &to_tgt) == 1)
                StageStateMachine_QueueNext(ai, ai->state_charge);
            else
                StageStateMachine_QueueNext(ai, ai->state_idle);
        } else {
            EnemyParu_BolixAiFindTarget(ai);
            StageStateMachine_QueueNext(ai, ai->state_idle);
        }
    }
}
