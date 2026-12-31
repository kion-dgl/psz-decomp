// FUN_overlay_28__02199420 - readable. matched: src/ov028/FUN_overlay_28__02199420.c
/* Smoothly rotate Frunaked yaw toward a target position with sine-eased angular speed. */
#define OV_SELF_02199420
#include "psz_ov028.h"

unsigned int EnemyParu_FrunakedTurnTowardTarget(EnemyParuFrunakedActor *actor, const EnemyParuVec3 *target_pos, int turn_rate)
{
    EnemyParuVec3 cur_pos = actor->pos;
    EnemyParuVec3 to_target, norm_z, norm_x;
    unsigned short desired_yaw, yaw_gap, turn_step;
    int turn_left, eased_rate, speed_dt;
    long long mul_acc;

    vec3_set(&to_target,
             OV028_SUB_U32(target_pos->x, cur_pos.x),
             OV028_SUB_U32(target_pos->y, cur_pos.y),
             OV028_SUB_U32(target_pos->z, cur_pos.z));
    norm_z = to_target;
    G8Vec3_NormalizeInPlace(&norm_z);
    desired_yaw = FX_AcosIdx(norm_z.z);
    norm_x = to_target;
    G8Vec3_NormalizeInPlace(&norm_x);
    if (norm_x.x < 0)
        desired_yaw = OV_U16(ENEMY_PARU_ANGLE_FULL - desired_yaw);
    yaw_gap = OV_U16(desired_yaw - actor->yaw);
    turn_left = 0;
    if (yaw_gap >= ENEMY_PARU_ANGLE_HALF) {
        yaw_gap = OV_U16(ENEMY_PARU_ANGLE_FULL - yaw_gap);
        turn_left = 1;
    }
    mul_acc = OV_S64(turn_rate) * g_EnemyParu_SinCosTable[OV028_HALF_ANGLE_SIN_IDX(yaw_gap)];
    eased_rate = OV028_FX_ROUND_SHIFT(mul_acc);
    mul_acc = OV_S64(eased_rate) * ENEMY_PARU_TURN_DEG_TO_IDX;
    turn_step = OV_U16(OV028_FX_ROUND_SHIFT(mul_acc));
    speed_dt = G8EnemyActor_GetSpeed(actor);
    mul_acc = OV_S64(turn_step) * speed_dt;
    turn_step = OV_U16(OV028_FX_ROUND_SHIFT(mul_acc));
    if (turn_step > yaw_gap)
        turn_step = yaw_gap;
    if (turn_left)
        desired_yaw = OV_U16(actor->yaw - turn_step);
    else
        desired_yaw = OV_U16(turn_step + actor->yaw);
    actor->yaw = desired_yaw;
    return yaw_gap;
}
