// FUN_overlay_28__0219b9dc - readable. matched: src/ov028/FUN_overlay_28__0219b9dc.c
/* Enter Izmaela strafe state, selecting left or right orbit direction around the target. */
#define OV_SELF_0219B9DC
#define OV028_ARM_MATH_PRAGMA
#include "psz_ov028.h"

void EnemyParu_IzmaelaStrafeEnter(EnemyParuIzmaelaStrafeState *state)
{
    struct {
        EnemyParuVec3 tgt_fwd;
        EnemyParuVec3 to_tgt;
    } work;
    EnemyParuIzmaelaAi *ai = OV_PTR(EnemyParuIzmaelaAi *, state->ai_ctrl);
    void *actor = state->actor;
    int tgt_id = ai->target_handle;
    int orbit_side;

    if (!StageActor_GetDeltaToTarget(actor, tgt_id, &work.to_tgt)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    if (!PartyActor_GetForwardVector(actor, tgt_id, &work.tgt_fwd)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    orbit_side = ai->strafe_dir;
    if (orbit_side == 0) {
        Math_RotateVecY(&work.to_tgt, ENEMY_PARU_ANGLE_QUARTER);
        orbit_side = Arm_VecDotV5(&work.tgt_fwd, &work.to_tgt) < 0 ? 1 : 2;
        ai->strafe_dir = orbit_side;
    }
    if (orbit_side == 1) {
        state->strafe_angle = ENEMY_PARU_ANGLE_STRAFE_LEFT;
        StageEvent_StartTrack(actor, 0, 4, ENEMY_PARU_FX_ONE, 0);
    } else {
        state->strafe_angle = ENEMY_PARU_ANGLE_STRAFE_RIGHT;
        StageEvent_StartTrack(actor, 0, 5, ENEMY_PARU_FX_ONE, 0);
    }
    state->elapsed = 0;
}
