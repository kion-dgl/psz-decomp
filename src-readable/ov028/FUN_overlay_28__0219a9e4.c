// FUN_overlay_28__0219a9e4 - readable. matched: src/ov028/FUN_overlay_28__0219a9e4.c
/* Steer Izmaela toward its target during idle until animation track 0 is ending. */
#define OV_SELF_0219A9E4
#include "psz_ov028.h"

void EnemyParu_IzmaelaIdleUpdate(EnemyParuStateBase *state)
{
    struct {
        EnemyParuVec3 steer_vec;
        EnemyParuVec3 to_tgt;
    } work;
    void *actor = state->actor;
    EnemyParuIzmaelaAi *ai = OV_PTR(EnemyParuIzmaelaAi *, state->ai_ctrl);
    int turn_rate;

    if (StageActor_GetDeltaToTarget(actor, ai->target_handle, &work.to_tgt) == 1) {
        if (work.to_tgt.x || work.to_tgt.y || work.to_tgt.z)
            StageVec3_NormalizeHw(&work.to_tgt, &work.to_tgt);
        turn_rate = g_EnemyParu_IzmaelaIdleTurnRate;
        work.steer_vec.x = OV028_FX_MUL_I(work.to_tgt.x, turn_rate);
        work.steer_vec.y = OV028_FX_MUL_I(work.to_tgt.y, turn_rate);
        work.steer_vec.z = OV028_FX_MUL_I(work.to_tgt.z, turn_rate);
        EnemyParu_IzmaelaSteerByDir(actor, &work.steer_vec);
    }
    if (StageEvent_IsTrackEnding(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
