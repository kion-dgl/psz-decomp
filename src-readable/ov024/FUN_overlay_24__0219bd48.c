// FUN_overlay_24__0219bd48 - readable. matched: src/ov024/FUN_overlay_24__0219bd48.c
/* Enter Hyena lunge state: normalize delta to target, cache lunge velocities, and play anim 5. */
#define OV_SELF_0219BD48
#include "psz_ov024.h"

void EnemyGurhacia_HyenaLungeState_Enter(EnemyGurhaciaDualVecState *state)
{
    struct {
        EnemyGurhaciaVec3 move_vel;
        EnemyGurhaciaVec3 turn_vel;
        EnemyGurhaciaVec3 dir;
    } frame;
    EnemyGurhaciaHyenaAi *ai_ctrl = OV_PTR(EnemyGurhaciaHyenaAi *, state->ai_ctrl);
    void *actor = state->actor;

    if (!StageActor_GetDeltaToTarget(actor, ai_ctrl->target_id, &frame.dir)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    if (frame.dir.x || frame.dir.y || frame.dir.z)
        StageVec3_NormalizeHw(&frame.dir, &frame.dir);
    CurveVec3_ScaleFx32(&frame.turn_vel, &frame.dir, &g_EnemyGurhacia_HyenaLungeTurnSpeed);
    state->turn_vel = frame.turn_vel;
    CurveVec3_ScaleFx32(&frame.move_vel, &frame.dir, &g_EnemyGurhacia_HyenaLungeMoveSpeed);
    state->move_vel = frame.move_vel;
    StageEvent_StartTrack(actor, 0, 5, ENEMY_GURHACIA_FX_ONE, 0);
}
