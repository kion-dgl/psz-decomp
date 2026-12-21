// FUN_overlay_28__021986c4 - readable. matched: src/ov028/FUN_overlay_28__021986c4.c
/* Smoothly rotate Pobomma yaw toward a target position with sine-eased angular speed. */
#define OV_SELF_021986C4
#define OV028_ARM_MATH_PRAGMA
#include "psz_ov028.h"

unsigned int EnemyParu_PobommaTurnTowardTarget(EnemyParuPobommaActor *actor, const EnemyParuVec3 *target_pos, int turn_rate, int yaw_offset)
{
    EnemyParuVec3 cur_pos = actor->pos;
    EnemyParuVec3 to_target, norm_z, norm_x;
    unsigned short desired_yaw, yaw_gap, turn_step;
    int turn_left, eased_rate, speed_dt;
    long long mul_acc;

    G10_Vec3Sub(&to_target, target_pos, &cur_pos);
    norm_z = to_target;
    G8Vec3_NormalizeInPlace(&norm_z);
    desired_yaw = FX_AcosIdx(norm_z.z);
    norm_x = to_target;
    G8Vec3_NormalizeInPlace(&norm_x);
    if (norm_x.x < 0)
        desired_yaw = OV_U16(ENEMY_PARU_ANGLE_FULL - desired_yaw);
    yaw_gap = OV_U16(OV_U16(desired_yaw - actor->yaw) - OV_U32(yaw_offset));
    turn_left = 0;
    if (yaw_gap >= ENEMY_PARU_ANGLE_HALF) {
        yaw_gap = OV_U16(ENEMY_PARU_ANGLE_FULL - yaw_gap);
        turn_left = 1;
    }
    mul_acc = OV_S64(turn_rate) * g_EnemyParu_SinCosTable[OV028_HALF_ANGLE_SIN_IDX(yaw_gap)];
    eased_rate = OV_S32(OV028_FX_ROUND_SHIFT_U(mul_acc) + OV_U32(ENEMY_PARU_FX_ONE));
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
