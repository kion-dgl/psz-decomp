// FUN_overlay_30__02199f60 - readable. matched: src/ov030/FUN_overlay_30__02199f60.c
/* Step Phobos boomerang blade flight, homing turn, banking spin matrix, collider, and trail VFX. */
#define OV_SELF_02199F60
#define OV030_ARM_MATH_PRAGMA
#include "psz_ov030.h"

void EnemyShrine_PhobosBladeUpdate(EnemyShrinePhobosActor *actor)
{
    EnemyShrineVec3 target_pos, aim_dir;
    EnemyShrineMtx33 rot_mtx, spin_mtx, bank_mtx, yaw_mtx;
    EnemyShrineVec3 home_delta;
    int frame_dt = G8EnemyActor_GetSpeed(actor);
    EnemyShrinePhobosBlade *blade = actor->blade;
    int home_dist_sq, aim_dist_sq, move_step, sc_idx, damped_bank;
    EnemyShrineEffectObj *trail_fx;

    if (blade->returning) {
        if (!(g_EnemyShrine_PhobosBladeInitGuards[0] & 1)) {
            g_EnemyShrine_PhobosBladeParams[1] = 0x3000;
            g_EnemyShrine_PhobosBladeInitGuards[0] |= 1;
        }
        if (!(g_EnemyShrine_PhobosBladeInitGuards[1] & 1)) {
            Fx32_MulToDst(g_EnemyShrine_PhobosBladeCatchDistSq, &g_EnemyShrine_PhobosBladeCatchDist, &g_EnemyShrine_PhobosBladeCatchDist);
            g_EnemyShrine_PhobosBladeInitGuards[1] |= 1;
        }
        G10_Vec3Sub(&home_delta, &blade->pos, &actor->pos);
        G10_Vec3Length(&home_dist_sq, &home_delta);
        if (OV030_ENUM_BOOL(home_dist_sq <= g_EnemyShrine_PhobosBladeParams[0])) {
            EnemyShrine_PhobosBladeRecall(actor);
            EnemyShrine_PhobosSetSheathedVisible(actor, 1);
            return;
        }
    } else {
        blade->timer -= frame_dt;
        if (OV030_ENUM_BOOL(blade->timer <= g_EnemyShrine_ZeroFx)) {
            blade->target_id = actor->actor_id;
            blade->returning = 1;
        }
    }

    if (G10_ActorGetWorldPos(blade->target_id, &target_pos)) {
        ov_u16 prev_yaw = blade->yaw;
        G10_Vec3Sub(&aim_dir, &target_pos, &blade->pos);
        aim_dir.y = 0;
        G10_Vec3Length(&aim_dist_sq, &aim_dir);
        if (OV030_ENUM_BOOL(aim_dist_sq > g_EnemyShrine_ZeroFx)) {
            ov_u16 desired_yaw, yaw_gap, turn_step;
            int turn_pos;
            if (aim_dir.x || aim_dir.y || aim_dir.z)
                StageVec3_NormalizeHw(&aim_dir, &aim_dir);
            desired_yaw = FX_AcosIdx(aim_dir.z);
            if (aim_dir.x < 0)
                desired_yaw = OV_U16(ENEMY_SHRINE_ANGLE_FULL - desired_yaw);
            yaw_gap = OV_U16(desired_yaw - prev_yaw);
            turn_pos = 1;
            if (yaw_gap >= ENEMY_SHRINE_ANGLE_HALF) {
                yaw_gap = OV_U16(ENEMY_SHRINE_ANGLE_FULL - yaw_gap);
                turn_pos = 0;
            }
            if (blade->returning) {
                blade->turn_rate += 60;
                if (blade->turn_rate > 0x71c)
                    blade->turn_rate = 0x71c;
            }
            turn_step = OV030_FX_MUL_U16_LL(blade->turn_rate, frame_dt);
            if (yaw_gap >= turn_step) {
                if (turn_pos) {
                    desired_yaw = OV_U16(prev_yaw + turn_step);
                    blade->bank -= 182;
                } else {
                    desired_yaw = OV_U16(prev_yaw - turn_step);
                    blade->bank += 182;
                }
            }
            blade->yaw = desired_yaw;
        }
    }

    sc_idx = OV030_SINCOS_IDX(blade->yaw);
    Fx32_MulToDst(&move_step, &blade->speed, &frame_dt);
    {
        int trig_val = g_EnemyShrine_SinCosTable[sc_idx];
        ov_s64 step_fx = move_step;
        blade->pos.x += OV030_FX_ROUND_LL(OV_S64(trig_val) * step_fx);
        trig_val = g_EnemyShrine_SinCosTable[sc_idx + 1];
        blade->pos.z += OV030_FX_ROUND_LL(OV_S64(trig_val) * step_fx);
    }

    ModelPartList_SetPartOffset(actor, 3, &blade->pos);
    ColliderPool_SetSlotPos(actor, blade->col_handle, &blade->pos);
    NITRO_V4_MtxIdentity33(&rot_mtx);

    blade->spin += OV030_FX_MUL(frame_dt, 0x1c71);
    sc_idx = OV030_SINCOS_IDX(blade->spin);
    G10_MtxRotY33(&spin_mtx, g_EnemyShrine_SinCosTable[sc_idx], g_EnemyShrine_SinCosTable[sc_idx + 1]);

    damped_bank = OV030_FX_MUL(blade->bank, 0xf33);
    blade->bank = damped_bank;
    if (G9Math_Abs(damped_bank) > 0x1555) {
        if (damped_bank > 0)
            blade->bank = 0x1555;
        else
            blade->bank = -0x1555;
    }

    sc_idx = OV030_SINCOS_IDX(OV_U16(blade->bank));
    G9Mtx_RotZ33(&bank_mtx, g_EnemyShrine_SinCosTable[sc_idx], g_EnemyShrine_SinCosTable[sc_idx + 1]);

    sc_idx = OV030_SINCOS_IDX(blade->yaw);
    G10_MtxRotY33(&yaw_mtx, g_EnemyShrine_SinCosTable[sc_idx], g_EnemyShrine_SinCosTable[sc_idx + 1]);

    FbMtx33_Concat(&spin_mtx, &bank_mtx, &rot_mtx);
    FbMtx33_Concat(&rot_mtx, &yaw_mtx, &rot_mtx);
    ModelPartList_SetPartRotMtx(actor, 3, &rot_mtx);

    trail_fx = OV_PTR(EnemyShrineEffectObj *, HandleTable_ResolveObject(actor, blade->effect_id));
    if (trail_fx) {
        trail_fx->pos = blade->pos;
        trail_fx->rot_mtx = rot_mtx;
    }
}
