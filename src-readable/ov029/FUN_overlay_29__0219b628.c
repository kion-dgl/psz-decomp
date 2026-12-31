// FUN_overlay_29__0219b628 - readable. matched: src/ov029/FUN_overlay_29__0219b628.c
/* Aim Arkzein toward its target during charge windup before entering rush phase. */
#define OV_SELF_0219B628
#include "psz_ov029.h"

void EnemyArca_ArkzeinChargeAim(EnemyArcaArkzeinChargeState *state)
{
    EnemyArcaArkzeinActor *actor = OV_PTR(EnemyArcaArkzeinActor *, state->actor);
    EnemyArcaArkzeinAi *ai = OV_PTR(EnemyArcaArkzeinAi *, state->ai_ctrl);
    EnemyArcaVec3 target_dir, cur_dir, next_dir, side_vec;
    int side_dot, target_dot, turn_dot;
    unsigned short cur_yaw;

    if (!StageActor_GetDeltaToTarget(actor, ai->target_id, &target_dir))
        return;
    if (target_dir.x || target_dir.y || target_dir.z)
        StageVec3_NormalizeHw(&target_dir, &target_dir);
    G8EnemyActor_GetForward(actor, &cur_dir);
    side_vec = cur_dir;
    Math_RotateVecY(&side_vec, ENEMY_ARCA_ANGLE_QUARTER);
    side_dot = Arm_VecDotV5(&side_vec, &target_dir);
    cur_yaw = actor->yaw;
    {
        int yaw_step = (side_dot > 0) ? 0x500 : 0xfb00;
        next_dir.x = 0;
        next_dir.y = 0;
        next_dir.z = ENEMY_ARCA_FX_ONE;
        Math_RotateVecY(&next_dir, OV_U16(yaw_step + cur_yaw));
    }
    target_dot = Arm_VecDotV5(&cur_dir, &target_dir);
    turn_dot = Arm_VecDotV5(&cur_dir, &next_dir);
    if (turn_dot > 0) {
        unsigned int closer = (target_dot > turn_dot);
        if (closer)
            next_dir = target_dir;
    }
    cur_dir = next_dir;
    StageActor_SetYawFromVec(actor, &cur_dir);
    if (StageEvent_IsTrackComplete(state->actor, 0))
        state->phase = 1;
}
