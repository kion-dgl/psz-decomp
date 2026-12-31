// FUN_overlay_24__02198a08 - readable. matched: src/ov024/FUN_overlay_24__02198a08.c
/* Update Snake burrow state: choose bite or lunge if a target nears, or time out. */
#define OV_SELF_02198A08
#include "psz_ov024.h"

void EnemyGurhacia_SnakeBurrowState_Update(EnemyGurhaciaTimerState *state)
{
    EnemyGurhaciaActorCommon *actor = OV_PTR(EnemyGurhaciaActorCommon *, state->actor);
    EnemyGurhaciaSnakeAi *ai_ctrl = OV_PTR(EnemyGurhaciaSnakeAi *, state->ai_ctrl);
    EnemyGurhaciaVec3 actor_pos = actor->pos;
    EnemyGurhaciaVec3 target_pos;
    int triggered;

    if (EnemyGurhacia_SnakeAi_GetTargetPos(ai_ctrl, &target_pos) == 1) {
        EnemyGurhaciaVec3 delta;
        int range_sq;
        unsigned int yaw_diff;
        long long dy, dx, dz;

        delta.x = target_pos.x - actor_pos.x;
        delta.y = target_pos.y - actor_pos.y;
        delta.z = target_pos.z - actor_pos.z;

        yaw_diff = EnemyGurhacia_SnakeActor_CalcYawDiff(actor, &delta);
        Fx32_MulToDst(&range_sq, &g_EnemyGurhacia_SnakeBurrowDetectRange,
                      &g_EnemyGurhacia_SnakeBurrowDetectRange);

        dy = delta.y;
        dx = delta.x;
        dz = delta.z;
        {
            int dz_sq = OV_S32((dz * dz + ENEMY_GURHACIA_FX_HALF) >> 12);
            int dx_sq = OV_S32((dx * dx + ENEMY_GURHACIA_FX_HALF) >> 12);
            int dy_sq = OV_S32((dy * dy + ENEMY_GURHACIA_FX_HALF) >> 12);
            triggered = !(dz_sq + (dx_sq + dy_sq) >= range_sq);
        }
        if (OV024_NONZERO(triggered)) {
            ai_ctrl->next_action = (yaw_diff < ENEMY_GURHACIA_ANGLE_QUARTER) ? 2 : 3;
            StageStateMachine_QueueDefault(ai_ctrl);
            return;
        }
    }

    triggered = !(g_EnemyGurhacia_ZeroFx < state->value);
    if (OV024_NONZERO(triggered)) {
        ai_ctrl->next_action = (ai_ctrl->target_id != ENEMY_GURHACIA_HANDLE_NONE) ? 3 : 4;
        StageStateMachine_QueueDefault(ai_ctrl);
    }

    state->value -= G8EnemyActor_GetSpeed(actor);
}
