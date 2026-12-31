// FUN_overlay_28__0219a058 - readable. matched: src/ov028/FUN_overlay_28__0219a058.c
/* Advance and steer Bolix during its charge state until the track is ending. */
#define OV_SELF_0219A058
#include "psz_ov028.h"

void EnemyParu_BolixChargeUpdate(EnemyParuBolixChargeState *state)
{
    void *actor = state->actor;
    EnemyParuVec3 fwd_vec;
    if (EnemyParu_BolixCanAdvance(actor) == 1) {
        int move_speed;
        G8EnemyActor_GetForward(actor, &fwd_vec);
        move_speed = state->forward_speed;
        fwd_vec.x = OV028_FX_MUL_I(fwd_vec.x, move_speed);
        fwd_vec.y = OV028_FX_MUL_I(fwd_vec.y, move_speed);
        fwd_vec.z = OV028_FX_MUL_I(fwd_vec.z, move_speed);
        EnemyParu_BolixMoveByDir(actor, &fwd_vec);
    }
    if (EnemyParu_BolixCanSteer(actor) == 1)
        EnemyParu_BolixSteerByDir(actor, &state->steer_vel);
    if (StageEvent_IsTrackEnding(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
