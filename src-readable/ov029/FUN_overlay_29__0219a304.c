// FUN_overlay_29__0219a304 - readable. matched: src/ov029/FUN_overlay_29__0219a304.c
/* Update Arkzein approach state: rotate toward target or march forward with tread SFX. */
#define OV_SELF_0219A304
#define OV029_ARM_DOT_PRAGMA
#define OV029_ARM_NORM_PRAGMA
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyArca_ArkzeinApproachUpdate(EnemyArcaApproachState *state)
{
    EnemyArcaVec3Cpp move_vel, target_dir, heading, turned, actor_pos, scaled, side_vec;
    EnemyArcaApproachActor *actor = state->actor;
    EnemyArcaArkzeinAi *ai = state->ai_ctrl;

    move_vel.x = 0;
    move_vel.y = 0;
    move_vel.z = 0;
    if (!StageActor_GetDeltaToTarget(actor, ai->target_id, &target_dir)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    if (target_dir.x || target_dir.y || target_dir.z)
        StageVec3_NormalizeHw(&target_dir, &target_dir);
    G8EnemyActor_GetForward(actor, &heading);
    {
        int align_dot = Arm_VecDotV5(&target_dir, &heading);
        int cos_thresh = (state->aligned == 1) ? g_EnemyArca_ArkzeinApproachKeepCos : g_EnemyArca_ArkzeinApproachEnterCos;
        state->aligned = OV_BOOL_TEST(align_dot > cos_thresh);
    }
    if (state->aligned == 1) {
        int march_speed = g_EnemyArca_ArkzeinApproachSpeed;
        scaled.x = OV029_FX_MUL_I(heading.x, march_speed);
        scaled.y = OV029_FX_MUL_I(heading.y, march_speed);
        scaled.z = OV029_FX_MUL_I(heading.z, march_speed);
        move_vel = scaled;
    } else {
        side_vec = heading;
        Math_RotateVecY(&side_vec, ENEMY_ARCA_ANGLE_QUARTER);
        int side_dot = Arm_VecDotV5(&side_vec, &target_dir);
        unsigned short cur_yaw = actor->yaw;
        int yaw_step = (side_dot > 0 ? 0x160 : 0xfea0);
        turned.x = 0;
        turned.y = 0;
        turned.z = ENEMY_ARCA_FX_ONE;
        Math_RotateVecY(&turned, OV_U16(yaw_step + cur_yaw));
        EnemyArcaFixed desired_dot(Arm_VecDotV5(&heading, &target_dir));
        EnemyArcaFixed turned_dot(Arm_VecDotV5(&heading, &turned));
        if (turned_dot.value > 0 && (desired_dot > turned_dot))
            turned = target_dir;
        heading = turned;
    }
    EnemyArca_ArkzeinMoveByDir(actor, &move_vel);
    StageActor_SetYawFromVec(actor, &heading);
    actor_pos = actor->pos;
    StageAudio_PlaySfxAtPos(actor, 15, 1, &actor_pos, 0);
}

#ifdef __cplusplus
}
#endif
