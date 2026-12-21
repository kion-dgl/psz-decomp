// FUN_overlay_28__0219a74c - readable. matched: src/ov028/FUN_overlay_28__0219a74c.c
/* Enter Bolix melee state, normalizing target direction into lunge velocity and starting track 5. */
#define OV_SELF_0219A74C
#include "psz_ov028.h"

void EnemyParu_BolixMeleeEnter(EnemyParuBolixMeleeState *state)
{
    struct {
        EnemyParuVec3 scaled_vel;
        EnemyParuVec3 to_tgt;
    } work;
    EnemyParuBolixAi *ai = OV_PTR(EnemyParuBolixAi *, state->ai_ctrl);
    void *actor = state->actor;
    int lunge_speed;

    if (!StageActor_GetDeltaToTarget(actor, ai->target_handle, &work.to_tgt)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    if (work.to_tgt.x || work.to_tgt.y || work.to_tgt.z)
        StageVec3_NormalizeHw(&work.to_tgt, &work.to_tgt);
    lunge_speed = g_EnemyParu_BolixMeleeSpeed;
    work.scaled_vel.x = OV028_FX_MUL_I(work.to_tgt.x, lunge_speed);
    work.scaled_vel.y = OV028_FX_MUL_I(work.to_tgt.y, lunge_speed);
    work.scaled_vel.z = OV028_FX_MUL_I(work.to_tgt.z, lunge_speed);
    state->lunge_vel = work.scaled_vel;
    StageEvent_StartTrack(actor, 0, 5, ENEMY_PARU_FX_ONE, 0);
}
