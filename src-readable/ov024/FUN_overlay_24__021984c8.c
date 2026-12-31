// FUN_overlay_24__021984c8 - readable. matched: src/ov024/FUN_overlay_24__021984c8.c
/* Update Snake bite state: chain bites while the target stays in range and front arc. */
#define OV_SELF_021984C8
#include "psz_ov024.h"

void EnemyGurhacia_SnakeBiteState_Update(EnemyGurhaciaTimerState *state)
{
    EnemyGurhaciaActorCommon *actor = OV_PTR(EnemyGurhaciaActorCommon *, state->actor);
    EnemyGurhaciaVec3 actor_pos, target_pos, delta;
    int range_sq;
    unsigned int yaw_diff;
    long long dy, dx, dz;
    int dz_sq, dx_sq, dy_sq, out_of_range;

    if (StageEvent_IsTrackEmpty(actor, 0) == 0)
        return;

    actor_pos = actor->pos;
    if (!EnemyGurhacia_SnakeAi_GetTargetPos(state->ai_ctrl, &target_pos)) {
        StageStateMachine_QueueDefault(state->ai_ctrl);
        return;
    }

    if (--state->value == 0) {
        StageStateMachine_QueueDefault(state->ai_ctrl);
        return;
    }

    delta.x = target_pos.x - actor_pos.x;
    delta.y = target_pos.y - actor_pos.y;
    delta.z = target_pos.z - actor_pos.z;

    yaw_diff = EnemyGurhacia_SnakeActor_CalcYawDiff(actor, &delta);
    Fx32_MulToDst(&range_sq, &g_EnemyGurhacia_SnakeBiteRange, &g_EnemyGurhacia_SnakeBiteRange);

    dy = delta.y;
    dx = delta.x;
    dz = delta.z;
    dz_sq = OV_S32((dz * dz + ENEMY_GURHACIA_FX_HALF) >> 12);
    dx_sq = OV_S32((dx * dx + ENEMY_GURHACIA_FX_HALF) >> 12);
    dy_sq = OV_S32((dy * dy + ENEMY_GURHACIA_FX_HALF) >> 12);

    out_of_range = !(dz_sq + (dx_sq + dy_sq) <= range_sq);
    if (OV024_NONZERO(out_of_range) || yaw_diff > ENEMY_GURHACIA_ANGLE_QUARTER)
        StageStateMachine_QueueDefault(state->ai_ctrl);
    else {
        EnemyGurhacia_SnakeActor_TurnToward(actor, &target_pos, ENEMY_GURHACIA_FX_HALF, 0);
        StageEvent_StartTrack(state->actor, 0, 6, ENEMY_GURHACIA_FX_ONE, 0);
    }
}
