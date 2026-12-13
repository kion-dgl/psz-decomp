// FUN_overlay_28__0219b3fc - readable. matched: src/ov028/FUN_overlay_28__0219b3fc.c
/* Evaluate target distance and queue Izmaela's backstep-orb, shot, strafe, approach, or idle state. */
#define OV_SELF_0219B3FC
#include "psz_ov028.h"

void EnemyParu_IzmaelaAiThink(EnemyParuIzmaelaAi *ai)
{
    EnemyParuVec3 to_tgt;
    long long dy;
    long long dx;
    long long dz;
    int dist_sq;
    unsigned int is_ready = ai->cur_state == ai->default_state;

    if (!is_ready)
        return;
    if (StageActor_GetDeltaToTarget(ai->actor, ai->target_handle, &to_tgt) == 1) {
        dx = OV_S64(to_tgt.x) * to_tgt.x;
        dy = OV_S64(to_tgt.y) * to_tgt.y;
        dz = OV_S64(to_tgt.z) * to_tgt.z;
        dist_sq = OV028_FX_ROUND_SHIFT_U(dx) + OV028_FX_ROUND_SHIFT_U(dy) + OV028_FX_ROUND_SHIFT_U(dz);
        if (EnemyParu_IzmaelaAiIsInCloseRange(ai, &dist_sq) == 1) {
            StageStateMachine_QueueNext(ai, ai->state_backstep_orb);
            return;
        }
        if (EnemyParu_IzmaelaAiIsInMidRange(ai, &dist_sq) == 1) {
            if (EnemyParu_IzmaelaAiCheckShotQuota(ai) == 1)
                StageStateMachine_QueueNext(ai, ai->state_ranged_shot);
            else
                StageStateMachine_QueueNext(ai, ai->state_strafe);
            return;
        }
        StageStateMachine_QueueNext(ai, ai->state_approach);
        ai->strafe_dir = 0;
    } else {
        EnemyParu_IzmaelaAiFindTarget(ai);
        StageStateMachine_QueueNext(ai, ai->state_idle);
        ai->strafe_dir = 0;
    }
}
