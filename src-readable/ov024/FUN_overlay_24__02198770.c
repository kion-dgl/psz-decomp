// FUN_overlay_24__02198770 - readable. matched: src/ov024/FUN_overlay_24__02198770.c
/* Update Snake lunge: predict target lead, clamp lunge speed, advance, decelerate, and finish. */
#define OV_SELF_02198770
#include "psz_ov024.h"

void EnemyGurhacia_SnakeLungeState_Update(EnemyGurhaciaTimerState *state)
{
    EnemyGurhaciaActorCommon *actor = OV_PTR(EnemyGurhaciaActorCommon *, state->actor);
    void *ai_ctrl;
    EnemyGurhaciaVec3 origin, target, target_vel, diff, dir, lead, scaled, norm, next_pos;
    int dist, frame_dt, step, speed, tbl_idx;

    if (OV024_ENUM_BOOL(actor->ext_flags & 1u) == 1 &&
        OV024_IS_TRUE(g_EnemyGurhacia_OneFx >= state->value)) {
        ai_ctrl = state->ai_ctrl;
        origin = actor->pos;
        if (EnemyGurhacia_SnakeAi_GetTargetPos(ai_ctrl, &target) == 1) {
            target_vel = g_EnemyGurhacia_ZeroVec3;
            EnemyGurhacia_SnakeAi_GetTargetVel(ai_ctrl, &target_vel);
            CurveVec3_ScaleFx32(&lead, &target_vel, &g_EnemyGurhacia_SnakeLungePredictTime);
            target.x += lead.x;
            target.y += lead.y;
            target.z += lead.z;
            vec3_set(&diff, target.x - origin.x, target.y - origin.y, target.z - origin.z);
            dist = VecFx32_LengthV5(&diff);
            if (OV024_IS_TRUE(dist < g_EnemyGurhacia_SnakeLungeParamsRaw[4]))
                dist = g_EnemyGurhacia_SnakeLungeParamsRaw[2];
            if (OV024_IS_TRUE(dist > g_EnemyGurhacia_SnakeLungeParamsRaw[3]))
                dist = OV024_VOLATILE_S32(g_EnemyGurhacia_SnakeLungeParamsRaw[3]);
            Fx32_DivPtr(&speed, &dist, &g_EnemyGurhacia_SnakeLungePredictTime);
            state->value = speed;
            EnemyGurhacia_SnakeActor_TurnToward(actor, &target, 0x1c00, 0);
        }
    }
    frame_dt = G8EnemyActor_GetSpeed(actor);
    Fx32_MulToDst(&step, &state->value, &frame_dt);
    tbl_idx = OV024_SINCOS_IDX(actor->yaw);
    dir.x = g_EnemyGurhacia_SinCosTable[tbl_idx];
    dir.y = 0;
    dir.z = g_EnemyGurhacia_SinCosTable[tbl_idx + 1];
    norm = dir;
    if (norm.x || norm.y || norm.z)
        StageVec3_NormalizeHw(&norm, &norm);
    CurveVec3_ScaleFx32(&scaled, &norm, &step);
    dir = scaled;
    {
        EnemyGurhaciaVec3 *cur_pos = &actor->pos;
        vec3_set(&next_pos, cur_pos->x + dir.x, cur_pos->y + dir.y, cur_pos->z + dir.z);
    }
    G8EnemyActor_SetPos(actor, &next_pos);
    if (OV024_IS_FALSE(actor->ext_flags & 1u))
        Fx32_MulInPlace(&state->value, g_EnemyGurhacia_SnakeLungeDecel);
    if (StageEvent_IsTrackEmpty(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
