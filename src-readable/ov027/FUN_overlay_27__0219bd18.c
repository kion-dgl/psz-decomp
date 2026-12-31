// FUN_overlay_27__0219bd18 - readable. matched: src/ov027/FUN_overlay_27__0219bd18.c
/* Enter the Tiger lunge-attack state: aim velocity at target and start lunge track 5. */
#define OV_SELF_0219BD18
#include "psz_ov027.h"

void EnemyMakara_TigerLungeEnter(EnemyMakaraTigerMoveState *state)
{
    EnemyMakaraTigerMoveFrame frame;
    EnemyMakaraTigerAi *ai = OV_PTR(EnemyMakaraTigerAi *, state->ai_ctrl);
    void *actor = state->actor;
    if (!StageActor_GetDeltaToTarget(actor, ai->target_handle, &frame.direction)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    if (frame.direction.x || frame.direction.y || frame.direction.z)
        StageVec3_NormalizeHw(&frame.direction, &frame.direction);
    CurveVec3_ScaleFx32(&frame.steer_vel, &frame.direction, &g_EnemyMakara_TigerLungeSteerSpeed);
    state->steer_vel = frame.steer_vel;
    CurveVec3_ScaleFx32(&frame.move_vel, &frame.direction, &g_EnemyMakara_TigerLungeMoveSpeed);
    state->move_vel = frame.move_vel;
    StageEvent_StartTrack(actor, 0, 5, ENEMY_MAKARA_FX_ONE, 0);
}
