// FUN_overlay_27__021993b8 - readable. matched: src/ov027/FUN_overlay_27__021993b8.c
/* Update the Armadillo wander state: probe floor ahead, turn smoothly, and step forward. */
#define OV_SELF_021993B8
#include "psz_ov027.h"

void EnemyMakara_ArmadilloWanderUpdate(EnemyMakaraArmadilloWanderState *state)
{
    EnemyMakaraArmadilloActor *actor = state->actor;
    EnemyMakaraVec3 *pos = &actor->pos;
    int delta = G8EnemyActor_GetSpeed(actor);
    EnemyMakaraVec3 probe, velocity, next_pos;
    int step_speed;
    int trig_idx;
    unsigned short cur_yaw, goal_yaw;

    if (!(g_EnemyMakara_ArmadilloWanderInitMask & 1)) {
        g_EnemyMakara_ArmadilloWanderParams[0] = 0x7800;
        g_EnemyMakara_ArmadilloWanderInitMask |= 1;
    }
    trig_idx = OV027_SINCOS_IDX(state->target_yaw);
    probe.x = g_EnemyMakara_SinCosTable[trig_idx];
    probe.y = 0;
    probe.z = g_EnemyMakara_SinCosTable[trig_idx + 1];
    CurveSpline_ScaleVec3InPlace(&probe, &g_EnemyMakara_ArmadilloWanderSpeed - 2);
    probe.x += pos->x;
    probe.y += pos->y;
    probe.z += pos->z;
    if (!G10_FloorCheckValid(&probe, ENEMY_MAKARA_FLOOR_CHECK_RADIUS)) {
        state->target_yaw += ENEMY_MAKARA_ANGLE_HALF;
        state->fast_turn = 1;
    }
    cur_yaw = actor->yaw;
    goal_yaw = state->target_yaw;
    if (cur_yaw != goal_yaw) {
        int turn_ccw = 1;
        unsigned short yaw_diff = OV_U16(goal_yaw - cur_yaw);
        long long turn_prod;
        unsigned short turn_step;

        if (yaw_diff >= ENEMY_MAKARA_ANGLE_HALF) {
            yaw_diff = OV_U16(ENEMY_MAKARA_ANGLE_FULL - yaw_diff);
            turn_ccw = 0;
        }
        if (state->fast_turn)
            turn_prod = OV_S64(delta) * 182;
        else
            turn_prod = OV_S64(delta) * 45;
        turn_step = OV_U16(OV027_FX_ROUND_SHIFT_H(turn_prod));
        if (yaw_diff < turn_step)
            cur_yaw = goal_yaw;
        else if (turn_ccw)
            cur_yaw = OV_U16(cur_yaw + turn_step);
        else
            cur_yaw = OV_U16(cur_yaw - turn_step);
        actor->yaw = cur_yaw;
    }
    trig_idx = OV027_SINCOS_IDX(cur_yaw);
    velocity.x = g_EnemyMakara_SinCosTable[trig_idx];
    velocity.y = 0;
    velocity.z = g_EnemyMakara_SinCosTable[trig_idx + 1];
    Fx32_MulToDst(&step_speed, &g_EnemyMakara_ArmadilloWanderSpeed, &delta);
    CurveSpline_ScaleVec3InPlace(&velocity, &step_speed);
    {
        EnemyMakaraVec3 *base_pos = &actor->pos;
        int nx = actor->pos.x + velocity.x;
        int nz = base_pos->z + velocity.z;
        int ny = base_pos->y + velocity.y;
        next_pos.x = nx;
        next_pos.y = ny;
        next_pos.z = nz;
    }
    G8EnemyActor_SetPos(actor, &next_pos);
    state->timer += delta;
    {
        int wander_done = !(state->timer < g_EnemyMakara_ArmadilloWanderParams[1]);
        if (OV027_IS_NZ(wander_done))
            StageStateMachine_QueueDefault(state->ai_ctrl);
    }
}
