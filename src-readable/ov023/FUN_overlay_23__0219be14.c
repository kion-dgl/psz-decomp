// FUN_overlay_23__0219be14 - readable. matched: src/ov023/FUN_overlay_23__0219be14.c
/* Evaluate range cones and timers to choose Mother attack actions. */
#define OV_SELF_0219BE14
#include "psz_ov023.h"

static inline int ov023_eval_fx_mul(int lhs, int rhs)
{
    return OV023_FX_MUL(lhs, rhs);
}

static inline int ov023_eval_eq(int lhs, int rhs)
{
    return OV_BOOL_TEST(lhs == rhs);
}

static inline int ov023_eval_le(int lhs, int rhs)
{
    return OV_BOOL_TEST(lhs <= rhs);
}

static inline int ov023_eval_lt(int lhs, int rhs)
{
    return OV_BOOL_TEST(lhs < rhs);
}

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_MotherPatEval(char *ai_host)
{
    char *actor_obj = OV023_CHAR_PTR_AT(ai_host, 4);
    int *eval_timers = OV_PTR(int *, ai_host + 128);
    int step_dt = G8EnemyActor_GetSpeed(actor_obj);
    unsigned short facing_yaw = OV_U16_AT(actor_obj, 68);
    EnemyTowerVec3PodUnion *actor_pos = OV_PTR(EnemyTowerVec3PodUnion *, actor_obj + 56);
    int cur_action = OV_S32_AT(ai_host, 236);

    if (ov023_eval_eq(cur_action, 4)) {
        int stagger_lim = ov023_eval_fx_mul(OV_S16_AT(actor_obj, 24), g_EnemyTower_MotherEvalParams[3]);
        int can_pick = 1;
        if (eval_timers[0] > stagger_lim) {
            EnemyTowerVec3PodUnion tgt_pos;
            if (EnemyTower_MotherAiGetTargetPos(ai_host, &tgt_pos)) {
                int diff_z = OV023_VOLATILE_S32(tgt_pos.z) - actor_pos->z;
                int diff_x = tgt_pos.x - actor_pos->x;
                int dist_sq = ov023_eval_fx_mul(diff_z, diff_z) + ov023_eval_fx_mul(diff_x, diff_x);
                if (ov023_eval_lt(dist_sq, g_EnemyTower_MotherEvalParams[4])) {
                    OV_S32_AT(ai_host, 244) = -g_EnemyTower_MotherEvalParams[0];
                    OV_S32_AT(ai_host, 248) = g_EnemyTower_MotherEvalParams[10];
                } else {
                    OV_S32_AT(ai_host, 244) = g_EnemyTower_MotherEvalParams[2];
                    OV_S32_AT(ai_host, 248) = g_EnemyTower_MotherEvalParams[1];
                }
                EnemyTower_MotherInitActionPair(ai_host + 236, 3);
                can_pick = 0;
            }
            eval_timers[0] = 0;
        }
        if (can_pick && ov023_eval_le(eval_timers[1], g_EnemyTower_ZeroFx)) {
            EnemyTowerConeQueryCpp close_query;
            EnemyTower_MotherInitConeQuery(&close_query);
            close_query.position = *actor_pos;
            close_query.yaw = facing_yaw;
            close_query.angle = 0x2000;
            close_query.flags |= 4;
            EnemyTower_MotherQuerySetMinDist(&close_query, 0x1800);
            EnemyTower_MotherQuerySetMaxDist(&close_query, 0x5000);
            close_query.id = OV_S32_AT(ai_host, 100);
            if (TargetQuery_TestRangeCone(&close_query)) {
                int cd_close;
                EnemyTower_MotherInitActionPair(ai_host + 236, 5);
                SaveUtil_RandInRange(&cd_close, &g_EnemyTower_MotherEvalRange3, &g_EnemyTower_MotherEvalRange2);
                eval_timers[1] = cd_close;
                can_pick = 0;
            }
        }
        if (can_pick && ov023_eval_le(eval_timers[2], g_EnemyTower_ZeroFx)) {
            EnemyTowerConeQueryCpp far_query;
            EnemyTower_MotherInitConeQuery(&far_query);
            far_query.position = *actor_pos;
            far_query.yaw = facing_yaw;
            far_query.angle = 0xe38;
            far_query.flags |= 4;
            EnemyTower_MotherQuerySetMinDist(&far_query, 0x5000);
            EnemyTower_MotherQuerySetMaxDist(&far_query, 0xa000);
            far_query.id = OV_S32_AT(ai_host, 100);
            if (TargetQuery_TestRangeCone(&far_query)) {
                int cd_far;
                EnemyTower_MotherInitActionPair(ai_host + 236, 6);
                SaveUtil_RandInRange(&cd_far, &g_EnemyTower_MotherEvalRange1, &g_EnemyTower_MotherEvalRange0);
                eval_timers[2] = cd_far;
            }
        }
    } else if (ov023_eval_eq(cur_action, -1))
        EnemyTower_MotherInitActionPair(ai_host + 236, 4);
    eval_timers[1] -= step_dt;
    eval_timers[2] -= step_dt;
}

#ifdef __cplusplus
}
#endif
