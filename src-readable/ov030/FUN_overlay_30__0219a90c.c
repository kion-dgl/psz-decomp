// FUN_overlay_30__0219a90c - readable. matched: src/ov030/FUN_overlay_30__0219a90c.c
/* Update Phobos approach state: rotate toward target and advance while outside stop distance. */
#define OV_SELF_0219A90C
#include "psz_ov030.h"

static inline int EnemyShrine_FxMul(int a, int b)
{
    return OV030_FX_MUL_I(a, b);
}

static inline int EnemyShrine_VecDot(const EnemyShrineVec3 *a, const EnemyShrineVec3 *b)
{
    return EnemyShrine_FxMul(a->z, b->z)
         + (EnemyShrine_FxMul(a->x, b->x) + EnemyShrine_FxMul(a->y, b->y));
}

void EnemyShrine_PhobosApproachUpdate(EnemyShrineStateBase *state)
{
    EnemyShrineActor *actor = state->actor;
    EnemyShrinePhobosAi *ai = OV_PTR(EnemyShrinePhobosAi *, state->ai_ctrl);
    EnemyShrineVec3 target_pos;
    EnemyShrineVec3 delta_vec;
    EnemyShrineVec3 next_pos;
    int frame_dt = G8EnemyActor_GetSpeed(actor);
    int move_step, dist_sq, turn_pos, sc_idx;
    unsigned short cur_yaw, yaw_gap, desired_yaw, turn_step;

    if (!EnemyShrine_PhobosAiGetTargetPos(ai, &target_pos))
        return;
    {
        EnemyShrineVec3 *actor_pos = &actor->pos;
        cur_yaw = actor->yaw;
        vec3_set(&delta_vec, target_pos.x - actor->pos.x, target_pos.y - actor_pos->y, target_pos.z - actor_pos->z);
    }
    delta_vec.y = 0;
    dist_sq = EnemyShrine_VecDot(&delta_vec, &delta_vec);
    if (delta_vec.x || delta_vec.y || delta_vec.z)
        StageVec3_NormalizeHw(&delta_vec, &delta_vec);
    desired_yaw = FX_AcosIdx(delta_vec.z);
    if (delta_vec.x < 0)
        desired_yaw = OV_U16(ENEMY_SHRINE_ANGLE_FULL - desired_yaw);
    yaw_gap = OV_U16(cur_yaw - desired_yaw);
    turn_pos = 0;
    if (yaw_gap >= ENEMY_SHRINE_ANGLE_HALF) {
        yaw_gap = OV_U16(ENEMY_SHRINE_ANGLE_FULL - yaw_gap);
        turn_pos = 1;
    }
    turn_step = OV030_FX_MUL_U16(frame_dt, 227);
    if (yaw_gap >= turn_step) {
        if (turn_pos)
            desired_yaw = OV_U16(cur_yaw + turn_step);
        else
            desired_yaw = OV_U16(cur_yaw - turn_step);
    }
    actor->yaw = desired_yaw;
    {
        int is_far = !(dist_sq <= g_EnemyShrine_PhobosApproachStopDistSq);
        if (OV030_BOOL_NEZ(is_far)) {
            EnemyShrineVec3 *cur_pos;
            int step_x, step_z;
            Fx32_MulToDst(&move_step, &g_EnemyShrine_PhobosApproachSpeed, &frame_dt);
            sc_idx = (desired_yaw >> 4) * 2;
            step_x = EnemyShrine_FxMul(g_EnemyShrine_SinCosTable[sc_idx], move_step);
            step_z = EnemyShrine_FxMul(g_EnemyShrine_SinCosTable[sc_idx + 1], move_step);
            cur_pos = &actor->pos;
            vec3_set(&next_pos, actor->pos.x + step_x, cur_pos->y, cur_pos->z + step_z);
            G8EnemyActor_SetPos(actor, &next_pos);
        }
    }
}
