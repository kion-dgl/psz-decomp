// FUN_overlay_29__02199c48 - readable. matched: src/ov029/FUN_overlay_29__02199c48.c
/* Update Korse aim state: steer toward target until the aim track completes. */
#define OV_SELF_02199C48
#include "psz_ov029.h"

void EnemyArca_KorseAimUpdate(EnemyArcaStateBase *state)
{
    struct {
        EnemyArcaVec3 scaled;
        EnemyArcaVec3 direction;
    } frame;
    void *actor = state->actor;
    int turn_speed;

    if (StageActor_GetDeltaToTarget(actor, EnemyArca_KorseAiGetTargetId(state->ai_ctrl), &frame.direction) == 1) {
        if (frame.direction.x || frame.direction.y || frame.direction.z)
            StageVec3_NormalizeHw(&frame.direction, &frame.direction);
        turn_speed = g_EnemyArca_KorseAimSpeed;
        frame.scaled.x = OV029_FX_MUL_I(frame.direction.x, turn_speed);
        frame.scaled.y = OV029_FX_MUL_I(frame.direction.y, turn_speed);
        frame.scaled.z = OV029_FX_MUL_I(frame.direction.z, turn_speed);
        EnemyArca_KorseSteerTowardDir(actor, &frame.scaled);
    }
    if (StageEvent_IsTrackComplete(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
