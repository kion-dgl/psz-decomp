// FUN_overlay_27__0219bc38 - readable. matched: src/ov027/FUN_overlay_27__0219bc38.c
/* Enter the Tiger prowl state: pick diagonal approach vector and start prowl track 2. */
#define OV_SELF_0219BC38
#include "psz_ov027.h"

void EnemyMakara_TigerProwlEnter(EnemyMakaraTigerMoveState *state)
{
    EnemyMakaraTigerMoveFrame frame;
    void *actor;
    EnemyMakaraTigerAi *ai;
    ai = OV_PTR(EnemyMakaraTigerAi *, state->ai_ctrl);
    actor = state->actor;
    if (!StageActor_GetDeltaToTarget(actor, ai->target_handle, &frame.direction)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    Math_RotateVecY(&frame.direction, StageActor_RandRange(actor, 2) == 0 ? ENEMY_MAKARA_ANGLE_EIGHTH : 0xe000u);
    if (frame.direction.x || frame.direction.y || frame.direction.z)
        StageVec3_NormalizeHw(&frame.direction, &frame.direction);
    CurveVec3_ScaleFx32(&frame.steer_vel, &frame.direction, &g_EnemyMakara_TigerProwlSteerSpeed);
    state->steer_vel = frame.steer_vel;
    CurveVec3_ScaleFx32(&frame.move_vel, &frame.direction, &g_EnemyMakara_TigerProwlMoveSpeed);
    state->move_vel = frame.move_vel;
    StageEvent_StartTrack(actor, 0, 2, ENEMY_MAKARA_FX_ONE, 0);
}
