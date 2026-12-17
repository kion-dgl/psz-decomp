// FUN_overlay_27__021988cc - readable. matched: src/ov027/FUN_overlay_27__021988cc.c
/* Update the Armadillo bounce-roll attack: windup, arcing hops, shockwaves, and recovery. */
#pragma opt_propagation off
#define OV_SELF_021988CC
#define OV027_ARM_MATH_PRAGMA
#include "psz_ov027.h"

void EnemyMakara_ArmadilloBounceRollUpdate(EnemyMakaraArmadilloBounceState *state)
{
    EnemyMakaraArmadilloActor *actor = OV_PTR(EnemyMakaraArmadilloActor *, state->actor);
    EnemyMakaraArmadilloAi *ai = OV_PTR(EnemyMakaraArmadilloAi *, state->ai_ctrl);
    int delta;
    short audio_pan1[2];
    int amplitude, height;
    short audio_pan2[2];
    int step_dist;
    delta = G8EnemyActor_GetSpeed(actor);
    switch (state->phase) {
    case 0: {
        EnemyMakaraVec3 target;
        if (OV027_ENUM_BOOL(state->elapsed >= g_EnemyMakara_ArmadilloBounceParams[0])) {
            EnemyMakara_ArmadilloEnableGuard(actor);
            state->phase = 1;
        } else if (state->spin_fx_handle == g_EnemyMakara_InvalidPropHandle &&
                   OV027_ENUM_BOOL(state->elapsed >= g_EnemyMakara_ArmadilloBounceParams[7]))
            state->spin_fx_handle = FieldPropMgr_SpawnActor(actor, 1, 1, 1);
        if (G10_ActorGetWorldPos(ai->target_handle, &target)) {
            EnemyMakaraVec3 dir;
            unsigned short cur_yaw = actor->yaw;
            unsigned short desired_yaw, yaw_diff;
            int turn_ccw;
            G10_Vec3Sub(&dir, &target, &actor->pos);
            G8Vec3_NormalizeInPlace(&dir);
            desired_yaw = FX_AcosIdx(dir.z);
            if (dir.x < 0)
                desired_yaw = OV_U16(ENEMY_MAKARA_ANGLE_FULL - desired_yaw);
            yaw_diff = OV_U16(desired_yaw - cur_yaw);
            turn_ccw = 1;
            if (yaw_diff >= ENEMY_MAKARA_ANGLE_HALF) {
                yaw_diff = OV_U16(ENEMY_MAKARA_ANGLE_FULL - yaw_diff);
                turn_ccw = 0;
            }
            if (yaw_diff >= ENEMY_MAKARA_TURN_STEP_SLOW) {
                if (turn_ccw)
                    desired_yaw = OV_U16(cur_yaw + ENEMY_MAKARA_TURN_STEP_SLOW);
                else
                    desired_yaw = OV_U16(cur_yaw - ENEMY_MAKARA_TURN_STEP_SLOW);
            }
            actor->yaw = desired_yaw;
            state->move_yaw = desired_yaw;
        }
        break;
    }
    case 1: {
        state->hop_timer += delta;
        if (OV027_ENUM_BOOL(state->hop_timer >= g_EnemyMakara_ArmadilloBounceParams[2])) {
            EnemyMakaraVec3 land_pos = actor->pos;
            unsigned short cur_yaw = actor->yaw;
            EnemyMakaraEffectObj *impact_fx;
            if (!OV027_ENUM_BOOL(ai->lock_flags & 2)) {
                ColliderPool_ReleaseSlot(actor, state->slam_collider);
                state->slam_collider = EffectPool_AllocSlot(actor, 1, 0, 0);
                ColliderPool_SetSlotPos(actor, state->slam_collider, &land_pos);
                state->slam_col_timer = g_EnemyMakara_ArmadilloBounceParams[5];
            }
            impact_fx = OV_PTR(EnemyMakaraEffectObj *, HandleTable_ResolveObject(actor, FieldPropMgr_SpawnActor(actor, 2, 0, 0)));
            if (impact_fx) {
                if (!(g_EnemyMakara_ArmadilloBounceInitMask[1] & 1)) {
                    g_EnemyMakara_ArmadilloBounceParams[8] = 0x59a;
                    g_EnemyMakara_ArmadilloBounceParams[9] = 0x59a;
                    g_EnemyMakara_ArmadilloBounceParams[10] = 0x59a;
                    g_EnemyMakara_ArmadilloBounceInitMask[1] |= 1;
                }
                impact_fx->pos = land_pos;
                impact_fx->yaw = cur_yaw;
                EffectNode_RefreshTransform(impact_fx);
                impact_fx->scale = g_EnemyMakara_ArmadilloBounceFxScale;
            }
            SubHud_CalcSpatialAudio(audio_pan1, SubHud_GetGlobalContext(), &land_pos, 0);
            StageAudio_PlayCue(8, 2, audio_pan1[0], audio_pan1[1], 4);
            state->bounce_count++;
            if (state->bounce_count >= state->max_bounces || OV027_ENUM_BOOL(ai->lock_flags & 2))
                state->finishing = 1;
            if (state->finishing) {
                EnemyMakaraVec3 grounded = land_pos;
                grounded.y = 0;
                actor->pos = grounded;
                FieldHandleTable_ReleaseEntry(actor, state->spin_fx_handle);
                state->spin_fx_handle = g_EnemyMakara_InvalidPropHandle;
                EnemyMakara_ArmadilloRequestStopRoll(actor);
                EnemyMakara_ArmadilloDisableGuard(actor);
                state->phase = 2;
            } else {
                EnemyMakaraVec3 target;
                state->hop_timer = g_EnemyMakara_ZeroFx;
                if (G10_ActorGetWorldPos(ai->target_handle, &target)) {
                    EnemyMakaraVec3 dir;
                    unsigned short desired_yaw, yaw_diff;
                    int turn_ccw;
                    G10_Vec3Sub(&dir, &target, &land_pos);
                    G8Vec3_NormalizeInPlace(&dir);
                    desired_yaw = FX_AcosIdx(dir.z);
                    if (dir.x < 0)
                        desired_yaw = OV_U16(ENEMY_MAKARA_ANGLE_FULL - desired_yaw);
                    yaw_diff = OV_U16(desired_yaw - cur_yaw);
                    turn_ccw = 1;
                    if (yaw_diff >= ENEMY_MAKARA_ANGLE_HALF) {
                        yaw_diff = OV_U16(ENEMY_MAKARA_ANGLE_FULL - yaw_diff);
                        turn_ccw = 0;
                    }
                    if (yaw_diff >= ENEMY_MAKARA_ANGLE_EIGHTH) {
                        if (turn_ccw)
                            desired_yaw = OV_U16(cur_yaw + ENEMY_MAKARA_ANGLE_EIGHTH);
                        else
                            desired_yaw = OV_U16(cur_yaw - ENEMY_MAKARA_ANGLE_EIGHTH);
                    }
                    state->move_yaw = OV_U16(desired_yaw + FieldRand_Mod(ENEMY_MAKARA_ANGLE_QUARTER) - ENEMY_MAKARA_ANGLE_EIGHTH);
                }
            }
        } else {
            long long dz, dx, step_dist64;
            int sin_z, sin_x;
            EnemyMakaraVec3 *cur_pos;
            unsigned short arc_phase, cur_yaw, yaw_diff;
            int trig_idx = OV027_SINCOS_IDX(state->move_yaw);
            EnemyMakaraVec3 next_pos;
            int turn_ccw;
            unsigned short goal_yaw;
            Fx32_MulToDst(&step_dist, &state->hop_speed, &delta);
            step_dist64 = step_dist;
            arc_phase = OV_U16(((state->hop_timer >> 12) << 15) / (g_EnemyMakara_ArmadilloBounceParams[2] >> 12));
            amplitude = g_EnemyMakara_ArmadilloBounceParams[4];
            height = g_EnemyMakara_SinCosTable[OV027_SINCOS_IDX(arc_phase)];
            Fx32_MulInPlace(&height, &amplitude);
            cur_pos = &actor->pos;
            sin_x = g_EnemyMakara_SinCosTable[trig_idx];
            dx = OV_S64(sin_x) * step_dist64;
            sin_z = g_EnemyMakara_SinCosTable[trig_idx + 1];
            dz = OV_S64(sin_z) * step_dist64;
            vec3_set(&next_pos, cur_pos->x + OV027_FX_ROUND_SHIFT(dx), cur_pos->y, cur_pos->z + OV027_FX_ROUND_SHIFT(dz));
            next_pos.y = height;
            G8EnemyActor_SetPos(actor, &next_pos);
            cur_yaw = actor->yaw;
            goal_yaw = state->move_yaw;
            turn_ccw = 1;
            yaw_diff = OV_U16(goal_yaw - cur_yaw);
            if (yaw_diff >= ENEMY_MAKARA_ANGLE_HALF) {
                yaw_diff = OV_U16(ENEMY_MAKARA_ANGLE_FULL - yaw_diff);
                turn_ccw = 0;
            }
            if (yaw_diff >= ENEMY_MAKARA_TURN_STEP_MED) {
                if (turn_ccw)
                    goal_yaw = OV_U16(cur_yaw + ENEMY_MAKARA_TURN_STEP_MED);
                else
                    goal_yaw = OV_U16(cur_yaw - ENEMY_MAKARA_TURN_STEP_MED);
            }
            actor->yaw = goal_yaw;
        }
        break;
    }
    case 2:
        if (!EnemyMakara_ArmadilloIsRolling(actor)) {
            EnemyMakara_ArmadilloSyncHitParts(actor);
            StageStateMachine_QueueDefault(ai);
        }
        break;
    }
    {
        EnemyMakaraEffectObj *spin_fx = OV_PTR(EnemyMakaraEffectObj *, HandleTable_ResolveObject(actor, state->spin_fx_handle));
        if (spin_fx) {
            EnemyMakaraVec3 fx_pos;
            if (!(g_EnemyMakara_ArmadilloBounceInitMask[0] & 1)) {
                g_EnemyMakara_ArmadilloBounceParams[3] = 5120;
                g_EnemyMakara_ArmadilloBounceInitMask[0] |= 1;
            }
            fx_pos = actor->pos;
            fx_pos.y += g_EnemyMakara_ArmadilloBounceParams[3];
            spin_fx->pos = fx_pos;
            spin_fx->yaw = actor->yaw;
            EffectNode_RefreshTransform(spin_fx);
            SubHud_CalcSpatialAudio(audio_pan2, SubHud_GetGlobalContext(), &fx_pos, 0);
            AudioMgr_PlayStreamSlot(8, 4, audio_pan2[0], audio_pan2[1], 4);
        }
    }
    if (state->slam_collider != g_EnemyMakara_InvalidColliderHandle) {
        state->slam_col_timer -= delta;
        if (OV027_ENUM_BOOL(state->slam_col_timer <= g_EnemyMakara_ZeroFx)) {
            ColliderPool_ReleaseSlot(actor, state->slam_collider);
            state->slam_collider = g_EnemyMakara_InvalidColliderHandle;
        }
    }
    if (!OV027_ENUM_BOOL(ai->lock_flags & 2)) {
        EnemyMakaraVec3 cur_pos = actor->pos;
        if (OV027_ENUM_BOOL(cur_pos.y >= g_EnemyMakara_ArmadilloBounceParams[1]))
            EnemyMakara_ArmadilloDisableHitParts(actor);
        else
            EnemyMakara_ArmadilloSyncHitParts(actor);
    }
    state->elapsed += delta;
}
