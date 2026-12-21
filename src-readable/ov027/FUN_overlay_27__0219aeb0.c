// FUN_overlay_27__0219aeb0 - readable. matched: src/ov027/FUN_overlay_27__0219aeb0.c
/* Enter the Bat swoop-attack state: aim velocity at target and start attack track 2. */
#define OV_SELF_0219AEB0
#include "psz_ov027.h"

void EnemyMakara_BatSwoopEnter(EnemyMakaraBatSwoopState *state)
{
    EnemyMakaraSwoopFrame frame;
    EnemyMakaraBatAi *ai = OV_PTR(EnemyMakaraBatAi *, state->ai_ctrl);
    void *actor = state->actor;
    int swoop_speed;
    if (!StageActor_GetDeltaToTarget(actor, ai->target_handle, &frame.direction)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    if (frame.direction.x || frame.direction.y || frame.direction.z)
        StageVec3_NormalizeHw(&frame.direction, &frame.direction);
    swoop_speed = g_EnemyMakara_BatSwoopSpeed;
    frame.scaled.x = OV027_FX_MUL_I(frame.direction.x, swoop_speed);
    frame.scaled.y = OV027_FX_MUL_I(frame.direction.y, swoop_speed);
    frame.scaled.z = OV027_FX_MUL_I(frame.direction.z, swoop_speed);
    state->velocity = frame.scaled;
    StageEvent_StartTrack(actor, 0, 2, ENEMY_MAKARA_FX_ONE, 0);
}
