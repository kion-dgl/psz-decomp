// FUN_overlay_26__02198b18 - readable. matched: src/ov026/FUN_overlay_26__02198b18.c
/* Enter Reyhound circle state: pick left/right and close/far strafe mode from target dot product. */
#define OV_SELF_02198B18
#define OV026_ARM_VEC_DOT
#include "psz_ov026.h"

void EnemyRioh_ReyhoundCircleEnter(EnemyRiohTimedState *state)
{
    EnemyRiohReyhoundAi *ai_ctrl = OV_PTR(EnemyRiohReyhoundAi *, state->ai_ctrl);
    void *actor = state->actor;
    int target_handle = ai_ctrl->target_handle;
    int dot = 0;
    int distance = 0;
    EnemyRiohVec3 direction;
    EnemyRiohVec3 facing;
    long long sq_x;
    long long sq_y;
    long long sq_z;

    if (!StageActor_GetDeltaToTarget(actor, target_handle, &direction)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    if (!PartyActor_GetForwardVector(actor, target_handle, &facing)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    Math_RotateVecY(&direction, ENEMY_RIOH_ANGLE_QUARTER);
    dot = Arm_VecDotV5(&facing, &direction);
    sq_z = OV_S64(direction.z) * direction.z;
    sq_x = OV_S64(direction.x) * direction.x;
    sq_y = OV_S64(direction.y) * direction.y;
    distance = OV_S32(OV026_FX_ROUND_SHIFT_U(sq_z) + (OV026_FX_ROUND_SHIFT_U(sq_x) + OV026_FX_ROUND_SHIFT_U(sq_y)));
    if (dot < 0) {
        state->timer = OV026_ENUM_BOOL(distance < g_EnemyRioh_ReyhoundCircleDistSq) ? 3 : 1;
        StageEvent_StartTrack(actor, 0, 4, ENEMY_RIOH_FX_ONE, 0);
    } else {
        state->timer = OV026_ENUM_BOOL(distance < g_EnemyRioh_ReyhoundCircleDistSq) ? 2 : 0;
        StageEvent_StartTrack(actor, 0, 3, ENEMY_RIOH_FX_ONE, 0);
    }
}
