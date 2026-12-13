// FUN_overlay_27__02198e88 - readable. matched: src/ov027/FUN_overlay_27__02198e88.c
/* Update the Armadillo roll-charge attack: windup, homing steer, wall bounce, and decel. */
#define OV_SELF_02198E88
#define OV027_ARM_MATH_PRAGMA
#include "psz_ov027.h"

void EnemyMakara_ArmadilloRollChargeUpdate(EnemyMakaraArmadilloRollState *state)
{
    EnemyMakaraVec3 target0, dir0, target1, dir1, front, left, right, motion, fx_pos, next_pos;
    int delta;
    EnemyMakaraScreenPos screen_hit, screen_loop;
    int step_dist;
    EnemyMakaraArmadilloActor *actor = OV_PTR(EnemyMakaraArmadilloActor *, state->actor);
    EnemyMakaraArmadilloAi *ai = OV_PTR(EnemyMakaraArmadilloAi *, state->ai_ctrl);
    EnemyMakaraEffectObj *spin_fx;
    unsigned short cur_yaw;

    delta = G8EnemyActor_GetSpeed(actor);

    switch (state->phase) {
    case 0:
        if (OV027_ENUM_BOOL(state->elapsed >= g_EnemyMakara_ArmadilloRollParams[6])) {
            EnemyMakara_ArmadilloEnableGuard(actor);
            state->roll_speed = g_EnemyMakara_ArmadilloRollParams[5];
            state->phase = 1;
        } else if (state->spin_fx_handle == g_EnemyMakara_InvalidPropHandle &&
                   OV027_ENUM_BOOL(state->elapsed >= g_EnemyMakara_ArmadilloRollParams[0])) {
            state->roll_collider = EffectPool_AllocSlot(actor, 0, 0, 0);
            state->spin_fx_handle = FieldPropMgr_SpawnActor(actor, 1, 1, 1);
        }
        if (G10_ActorGetWorldPos(ai->target_handle, &target0)) {
            unsigned short desired_yaw, yaw_diff;
            int turn_ccw;
            cur_yaw = actor->yaw;
            G10_Vec3Sub(&dir0, &target0, &actor->pos);
            G8Vec3_NormalizeInPlace(&dir0);
            desired_yaw = FX_AcosIdx(dir0.z);
            if (dir0.x < 0)
                desired_yaw = OV_U16(ENEMY_MAKARA_ANGLE_FULL - desired_yaw);
            yaw_diff = OV_U16(desired_yaw - cur_yaw);
            turn_ccw = 1;
            if (yaw_diff >= ENEMY_MAKARA_ANGLE_HALF) {
                yaw_diff = OV_U16(ENEMY_MAKARA_ANGLE_FULL - yaw_diff);
                turn_ccw = 0;
            }
            if (yaw_diff >= ENEMY_MAKARA_TURN_STEP_SLOW)
                desired_yaw = turn_ccw ? OV_U16(cur_yaw + ENEMY_MAKARA_TURN_STEP_SLOW) : OV_U16(cur_yaw - ENEMY_MAKARA_TURN_STEP_SLOW);
            actor->yaw = desired_yaw;
        }
        break;
    case 1: {
        unsigned short yaw_diff;
        int turn_ccw, turn_dt, trig_idx, bounced;
        const EnemyMakaraVec3 *actor_pos;
        if (G10_ActorGetWorldPos(0, &target1)) {
            unsigned short desired_yaw, turn_step, turn_limit;
            turn_dt = G8EnemyActor_GetSpeed(actor);
            cur_yaw = actor->yaw;
            G10_Vec3Sub(&dir1, &target1, &actor->pos);
            dir1.y = 0;
            G8Vec3_NormalizeInPlace(&dir1);
            desired_yaw = FX_AcosIdx(dir1.z);
            if (dir1.x < 0)
                desired_yaw = OV_U16(ENEMY_MAKARA_ANGLE_FULL - desired_yaw);
            yaw_diff = OV_U16(desired_yaw - cur_yaw);
            turn_ccw = 1;
            if (yaw_diff >= ENEMY_MAKARA_ANGLE_HALF) {
                yaw_diff = OV_U16(ENEMY_MAKARA_ANGLE_FULL - yaw_diff);
                turn_ccw = 0;
            }
            turn_step = OV027_FX_MUL_U16(turn_dt, 182);
            turn_limit = OV027_FX_MUL_U16(turn_dt, ENEMY_MAKARA_TURN_STEP_SLOW);
            if (yaw_diff < turn_limit)
                turn_step = OV_U16((turn_step * yaw_diff) / ENEMY_MAKARA_TURN_STEP_SLOW);
            if (turn_ccw)
                cur_yaw += turn_step;
            else
                cur_yaw -= turn_step;
            actor->yaw = cur_yaw;
        }
        if (!(g_EnemyMakara_ArmadilloRollInitMask[1] & 1)) {
            g_EnemyMakara_ArmadilloRollParams[1] = 8192;
            g_EnemyMakara_ArmadilloRollInitMask[1] |= 1;
        }
        actor_pos = &actor->pos;
        cur_yaw = actor->yaw;
        trig_idx = OV027_SINCOS_IDX(cur_yaw);
        front.x = g_EnemyMakara_SinCosTable[trig_idx];
        front.y = 0;
        front.z = g_EnemyMakara_SinCosTable[trig_idx + 1];
        CurveSpline_ScaleVec3InPlace(&front, &g_EnemyMakara_ArmadilloRollProbeDist);
        G10_Vec3AddInPlace(&front, actor_pos);

        trig_idx = OV027_SINCOS_IDX(OV_U16(cur_yaw - ENEMY_MAKARA_ANGLE_EIGHTH));
        left.x = g_EnemyMakara_SinCosTable[trig_idx];
        left.y = 0;
        left.z = g_EnemyMakara_SinCosTable[trig_idx + 1];
        CurveSpline_ScaleVec3InPlace(&left, &g_EnemyMakara_ArmadilloRollProbeDist);
        G10_Vec3AddInPlace(&left, actor_pos);

        trig_idx = OV027_SINCOS_IDX(OV_U16(cur_yaw + ENEMY_MAKARA_ANGLE_EIGHTH));
        right.x = g_EnemyMakara_SinCosTable[trig_idx];
        right.y = 0;
        right.z = g_EnemyMakara_SinCosTable[trig_idx + 1];
        CurveSpline_ScaleVec3InPlace(&right, &g_EnemyMakara_ArmadilloRollProbeDist);
        G10_Vec3AddInPlace(&right, actor_pos);

        bounced = 0;
        if (!G10_FloorCheckValid(&front, ENEMY_MAKARA_FLOOR_CHECK_RADIUS)) {
            actor->yaw = cur_yaw + ENEMY_MAKARA_ANGLE_HALF;
            bounced = 1;
        } else if (!G10_FloorCheckValid(&left, ENEMY_MAKARA_FLOOR_CHECK_RADIUS)) {
            actor->yaw = cur_yaw + ENEMY_MAKARA_ANGLE_EIGHTH_S;
            bounced = 1;
        } else if (!G10_FloorCheckValid(&right, ENEMY_MAKARA_FLOOR_CHECK_RADIUS)) {
            actor->yaw = cur_yaw - ENEMY_MAKARA_ANGLE_EIGHTH_S;
            bounced = 1;
        }
        if (bounced) {
            SubHud_CalcSpatialAudio(&screen_hit, SubHud_GetGlobalContext(), actor_pos, 0);
            StageAudio_PlayCue(8, 2, screen_hit.x, screen_hit.y, 4);
        }
        if (state->stopping) {
            if (EnemyMakara_ArmadilloIsRolling(actor))
                Fx32_MulInPlace(&state->roll_speed, &g_EnemyMakara_ArmadilloRollDecel);
            else {
                EnemyMakara_ArmadilloSyncHitParts(actor);
                StageStateMachine_QueueDefault(ai);
                state->roll_speed = g_EnemyMakara_ZeroFx;
            }
        } else if (OV027_ENUM_BOOL(state->elapsed >= state->duration) || OV027_ENUM_BOOL(ai->lock_flags & 2)) {
            FieldHandleTable_ReleaseEntry(actor, state->spin_fx_handle);
            state->spin_fx_handle = g_EnemyMakara_InvalidPropHandle;
            ColliderPool_ReleaseSlot(actor, state->roll_collider);
            state->roll_collider = g_EnemyMakara_InvalidColliderHandle;
            EnemyMakara_ArmadilloRequestStopRoll(actor);
            EnemyMakara_ArmadilloDisableGuard(actor);
            state->stopping = 1;
        }
        break;
    }
    }

    if (state->roll_speed > 0) {
        int trig_idx = OV027_SINCOS_IDX(actor->yaw);
        const EnemyMakaraVec3 *cur_pos;
        motion.x = g_EnemyMakara_SinCosTable[trig_idx];
        motion.y = 0;
        motion.z = g_EnemyMakara_SinCosTable[trig_idx + 1];
        Fx32_MulToDst(&step_dist, &state->roll_speed, &delta);
        CurveSpline_ScaleVec3InPlace(&motion, &step_dist);
        cur_pos = &actor->pos;
        vec3_set(&next_pos, cur_pos->x + motion.x, cur_pos->y + motion.y, cur_pos->z + motion.z);
        G8EnemyActor_SetPos(actor, &next_pos);
    }

    spin_fx = OV_PTR(EnemyMakaraEffectObj *, HandleTable_ResolveObject(actor, state->spin_fx_handle));
    if (spin_fx) {
        if (!(g_EnemyMakara_ArmadilloRollInitMask[0] & 1)) {
            g_EnemyMakara_ArmadilloRollParams[2] = 5120;
            g_EnemyMakara_ArmadilloRollInitMask[0] |= 1;
        }
        fx_pos = actor->pos;
        fx_pos.y = g_EnemyMakara_ArmadilloRollParams[2];
        spin_fx->pos = fx_pos;
        spin_fx->yaw = actor->yaw;
        EffectNode_RefreshTransform(spin_fx);
        SubHud_CalcSpatialAudio(&screen_loop, SubHud_GetGlobalContext(), &fx_pos, 0);
        AudioMgr_PlayStreamSlot(8, 4, screen_loop.x, screen_loop.y, 4);
    }

    ColliderPool_SetSlotPos(actor, state->roll_collider, &actor->pos);
    state->elapsed += delta;
}
