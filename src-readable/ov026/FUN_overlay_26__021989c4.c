// FUN_overlay_26__021989c4 - readable. matched: src/ov026/FUN_overlay_26__021989c4.c
/* Update Usanny idle timer; on expiry choose attack, chase, or wander based on target distance and angle. */
#define OV_SELF_021989C4
#include "psz_ov026.h"

void EnemyRioh_UsannyIdleUpdate(EnemyRiohTimedState *state)
{
    EnemyRiohBaseActor *actor = OV_PTR(EnemyRiohBaseActor *, state->actor);
    EnemyRiohUsannyAi *ai_ctrl;
    EnemyRiohVec3 position, target_pos, delta;
    unsigned short angle;
    int threshold;
    if (OV026_IS_TRUE(g_EnemyRioh_ZeroFx >= state->timer)) {
        ai_ctrl = OV_PTR(EnemyRiohUsannyAi *, state->ai_ctrl);
        position = actor->pos;
        if (EnemyRioh_UsannyAiGetTargetPos(ai_ctrl, &target_pos) == 1) {
            delta.x = target_pos.x - position.x;
            delta.y = target_pos.y - position.y;
            delta.z = target_pos.z - position.z;
            angle = EnemyRioh_UsannyCalcHeadingDiff(actor, &delta);
            Fx32_MulToDst(&threshold, &g_EnemyRioh_UsannyIdleRange, &g_EnemyRioh_UsannyIdleRange);
            if (OV026_IS_TRUE(ov026_fx_mul(delta.z, delta.z) + (ov026_fx_mul(delta.x, delta.x) + ov026_fx_mul(delta.y, delta.y)) < threshold) && angle < ENEMY_RIOH_ANGLE_QUARTER) {
                ai_ctrl->next_action = 1;
                StageStateMachine_QueueDefault(state->ai_ctrl);
            } else {
                if (FieldRand_Mod(7) < 5)
                    ai_ctrl->next_action = 2;
                else
                    ai_ctrl->next_action = 3;
                StageStateMachine_QueueDefault(ai_ctrl);
                return;
            }
        } else {
            ai_ctrl->next_action = 3;
            StageStateMachine_QueueDefault(ai_ctrl);
        }
    }
    state->timer -= G8EnemyActor_GetSpeed(actor);
}
