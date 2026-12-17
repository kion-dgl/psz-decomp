// FUN_overlay_23__0219c8dc - readable. matched: src/ov023/FUN_overlay_23__0219c8dc.c
/* Integrate Mother glide-combo acceleration, drag, and position. */
#define OV_SELF_0219C8DC
#define OV023_ARM_0205C86C
#define OV023_ARM_0205CC08
#define OV023_CUSTOM_ZERO_FX
#define OV023_CUSTOM_GLIDE_PARAMS
#include "psz_ov023.h"

#pragma block_assign on
#pragma always_inline on

static inline int ov023_glide_lt(int lhs, int rhs)
{
    if (lhs < rhs)
        return 1;
    return 0;
}

static inline int ov023_glide_gt(int lhs, int rhs)
{
    if (lhs > rhs)
        return 1;
    return 0;
}

static inline int ov023_glide_ne(int lhs, int rhs)
{
    if (lhs != rhs)
        return 1;
    return 0;
}

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_MotherGlideStepMove(EnemyTowerGlideMoveState *state_obj)
{
    EnemyTowerGlideMoveActor *actor_obj = state_obj->actor;
    EnemyTowerVec3 *origin_pos = &actor_obj->pos;
    EnemyTowerVec3 dir_vec, radial_step_vec, side_vec, side_move_vec, probe_vec;
    EnemyTowerFixed step_dt;
    int tgt_dist;
    unsigned short facing_yaw;

    step_dt.v = G8EnemyActor_GetSpeed(actor_obj);
    G10_Vec3Sub(&dir_vec, &state_obj->center, origin_pos);
    tgt_dist = VecFx32_LengthV5(&dir_vec);
    G8Vec3_NormalizeInPlace(&dir_vec);
    facing_yaw = FX_AcosIdx(dir_vec.z);
    if (dir_vec.x < 0)
        facing_yaw = OV_U16(0x10000 - facing_yaw);

    {
        int center_dist = state_obj->target_dist.v;
        int dist_margin = g_EnemyTower_MotherGlideParams[14].v;
        int hi_bound = center_dist + dist_margin;
        int lo_bound = center_dist - dist_margin;
        if (ov023_glide_lt(tgt_dist, lo_bound) || ov023_glide_lt(hi_bound, tgt_dist)) {
            if (ov023_glide_gt(tgt_dist, center_dist))
                state_obj->radial_vel.v += state_obj->radial_accel.v;
            else
                state_obj->radial_vel.v -= state_obj->radial_accel.v;
            if (ov023_glide_ne(state_obj->radial_cap.v, state_obj->radial_goal.v)) {
                EnemyTowerFixed div_step, cap_gap, ten_fx;
                ten_fx.v = 0xa000;
                cap_gap.v = state_obj->radial_goal.v - state_obj->radial_cap.v;
                Fx32_DivPtr(&div_step, &cap_gap, &ten_fx);
                state_obj->radial_cap.v += div_step.v;
            }
            EnemyTowerFixed abs_radial;
            Fx32_AbsToDst(&abs_radial, &state_obj->radial_vel);
            if (ov023_glide_gt(abs_radial.v, state_obj->radial_cap.v)) {
                if (ov023_glide_gt(state_obj->radial_vel.v, g_EnemyTower_ZeroFx.v))
                    state_obj->radial_vel = state_obj->radial_cap;
                else
                    state_obj->radial_vel.v = -state_obj->radial_cap.v;
            }
        }
    }

    Fx32_MulInPlace(&state_obj->radial_vel, &state_obj->radial_drag);
    radial_step_vec = dir_vec;
    {
        EnemyTowerFixed radial_scaled;
        Fx32_MulToDst(&radial_scaled, &state_obj->radial_vel, &step_dt);
        G8Vec3_ScaleFixed(&radial_step_vec, radial_scaled.v);
    }
    EnemyTower_MotherApplyPosDelta(actor_obj, &radial_step_vec);

    if (state_obj->strafe_dir) {
        if (state_obj->strafe_dir == 1)
            state_obj->side_vel.v += state_obj->side_accel.v;
        else
            state_obj->side_vel.v -= state_obj->side_accel.v;
        if (ov023_glide_ne(state_obj->side_cap.v, state_obj->side_goal.v)) {
            EnemyTowerFixed div_step, cap_gap, ten_fx;
            ten_fx.v = 0xa000;
            cap_gap.v = state_obj->side_goal.v - state_obj->side_cap.v;
            Fx32_DivPtr(&div_step, &cap_gap, &ten_fx);
            state_obj->side_cap.v += div_step.v;
        }
        EnemyTowerFixed abs_side;
        Fx32_AbsToDst(&abs_side, &state_obj->side_vel);
        if (ov023_glide_gt(abs_side.v, state_obj->side_cap.v)) {
            if (ov023_glide_gt(state_obj->side_vel.v, g_EnemyTower_ZeroFx.v))
                state_obj->side_vel = state_obj->side_cap;
            else
                state_obj->side_vel.v = -state_obj->side_cap.v;
        }
    }

    Fx32_MulInPlace(&state_obj->side_vel, &state_obj->side_drag);
    {
        int trig_idx = OV023_SINCOS_IDX(OV_U16(facing_yaw - 0x4000));
        side_vec.x = g_EnemyTower_SinCosTable[trig_idx];
        side_vec.y = 0;
        side_vec.z = g_EnemyTower_SinCosTable[trig_idx + 1];
    }
    side_move_vec = side_vec;
    if (state_obj->side_vel.v < 0)
        G8Vec3_ScaleFixed(&side_move_vec, -ENEMY_TOWER_FX_ONE);
    probe_vec = side_move_vec;
    {
        EnemyTowerFixed side_scaled, abs_side_spd;
        Fx32_AbsToDst(&abs_side_spd, &state_obj->side_vel);
        Fx32_MulToDst(&side_scaled, &abs_side_spd, &step_dt);
        G8Vec3_ScaleFixed(&side_move_vec, side_scaled.v);
    }
    EnemyTower_MotherApplyPosDelta(actor_obj, &side_move_vec);

    if (state_obj->strafe_dir) {
        G8Vec3_ScaleFixed(&probe_vec, g_EnemyTower_MotherGlideParams[7].v);
        probe_vec.x += origin_pos->x;
        probe_vec.y += origin_pos->y;
        probe_vec.z += origin_pos->z;
        if (G10_FloorCheckValid(&probe_vec, StageActor_GetFloorStepHeight(actor_obj)) == 0)
            state_obj->strafe_dir = 0;
    }
}

#ifdef __cplusplus
}
#endif
