// FUN_overlay_27__0219a2a4 - readable. matched: src/ov027/FUN_overlay_27__0219a2a4.c
/* Update the Mole chase state: steer and advance toward target, then select an attack. */
#define OV_SELF_0219A2A4
#define OV027_VEC_VAL_API
#define OV027_ARM_MATH_PRAGMA
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyMakara_MoleChaseUpdate(EnemyMakaraMoleChaseStateCpp *state)
{
    if (!state->has_target)
        return;
    const EnemyMakaraVec3Cpp *cur_pos;
    EnemyMakaraActorCpp *actor = state->actor;
    EnemyMakaraMoleAi *ai = state->ai_ctrl;
    unsigned short yaw_gap = EnemyMakara_MoleTurnTowardTarget(actor, &state->target_pos);
    EnemyMakaraVec3Cpp delta = G10_Vec3Sub(state->target_pos, actor->pos);
    int trig_idx = OV027_SINCOS_IDX(actor->yaw);
    int frame_dt = G8EnemyActor_GetSpeed(actor);
    int step_dist;
    Fx32_MulToDst(&step_dist, &g_EnemyMakara_MoleChaseSpeed, &frame_dt);
    int dx = ov027_fx_mul(g_EnemyMakara_SinCosTable[trig_idx], step_dist);
    int dz = ov027_fx_mul(g_EnemyMakara_SinCosTable[trig_idx + 1], step_dist);
    cur_pos = &actor->pos;
    G8EnemyActor_SetPos(actor, vec3_set(cur_pos->x + dx, cur_pos->y, cur_pos->z + dz));
    if ((yaw_gap < ENEMY_MAKARA_ANGLE_EIGHTH &&
         OV_BOOL_TEST(OV027_FX_MUL(delta.x, delta.x) + OV027_FX_MUL(delta.y, delta.y) + OV027_FX_MUL(delta.z, delta.z) < g_EnemyMakara_MoleChaseRanges[2])) ||
        state->timer > 0x3c000) {
        EnemyMakaraVec3Cpp live_target;
        if (!EnemyMakara_MoleAiGetTargetPos(ai, &live_target)) {
            ai->next_action = 1;
            StageStateMachine_QueueDefault(state->ai_ctrl);
        }
        EnemyMakaraVec3Cpp origin = actor->pos;
        EnemyMakaraVec3Cpp live_delta = G10_Vec3Sub(live_target, origin);
        unsigned short live_angle = EnemyMakara_MoleCalcHeadingDiff(actor, &live_delta);
        if (live_angle < ENEMY_MAKARA_ANGLE_EIGHTH && OV_BOOL_TEST(VecFx32_LengthV5(&live_delta) < g_EnemyMakara_MoleChaseRanges[1])) {
            ai->next_action = 3;
            StageStateMachine_QueueDefault(state->ai_ctrl);
        } else if (live_angle < ENEMY_MAKARA_ANGLE_EIGHTH && OV_BOOL_TEST(VecFx32_LengthV5(&live_delta) < g_EnemyMakara_MoleChaseRanges[0])) {
            ai->next_action = 4;
            StageStateMachine_QueueDefault(state->ai_ctrl);
        } else {
            ai->next_action = 1;
            StageStateMachine_QueueDefault(state->ai_ctrl);
        }
    }
    state->timer += G8EnemyActor_GetSpeed(actor);
}

#ifdef __cplusplus
}
#endif
