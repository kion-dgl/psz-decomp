// FUN_overlay_26__02199d4c - readable. matched: src/ov026/FUN_overlay_26__02199d4c.c
/* Enter Hildegigas punch state: compute normalized punch steer vector and start anim 3. */
#define OV_SELF_02199D4C
#include "psz_ov026.h"

void EnemyRioh_HildegigasPunchEnter(EnemyRiohTargetState *state)
{
    EnemyRiohPunchFrame frame;
    EnemyRiohHildegigasAi *ai_ctrl = OV_PTR(EnemyRiohHildegigasAi *, state->ai_ctrl);
    void *actor = state->actor;
    int speed;
    if (!StageActor_GetDeltaToTarget(actor, ai_ctrl->target_handle, &frame.direction)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    if (frame.direction.x || frame.direction.y || frame.direction.z)
        StageVec3_NormalizeHw(&frame.direction, &frame.direction);
    speed = g_EnemyRioh_HildegigasPunchSpeed;
    frame.scaled.x = OV026_FX_MUL(frame.direction.x, speed);
    frame.scaled.y = OV026_FX_MUL(frame.direction.y, speed);
    frame.scaled.z = OV026_FX_MUL(frame.direction.z, speed);
    state->target_pos = frame.scaled;
    StageEvent_StartTrack(actor, 0, 3, ENEMY_RIOH_FX_ONE, 0);
}
