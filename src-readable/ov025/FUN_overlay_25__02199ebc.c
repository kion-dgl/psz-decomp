// FUN_overlay_25__02199ebc - readable. matched: src/ov025/FUN_overlay_25__02199ebc.c
/* Smoothly turn the Frog actor yaw toward a target with a sine-scaled angular rate and optional offset. */
#define OV_SELF_02199EBC
#define OV025_ARM_ACOS
#include "psz_ov025.h"

unsigned int EnemyOzette_FrogTurnToward(EnemyOzetteFrogActor *actor, const EnemyOzetteVec3 *target,
                                        int turn_rate, int yaw_offset)
{
    EnemyOzetteVec3 origin = actor->pos;
    EnemyOzetteVec3 delta_vec, norm_z, norm_x;
    unsigned short desired_yaw, yaw_gap, turn_step;
    int turn_ccw, scaled_rate, dt;
    long long prod;

    G10_Vec3Sub(&delta_vec, target, &origin);
    norm_z = delta_vec;
    G8Vec3_NormalizeInPlace(&norm_z);
    desired_yaw = FX_AcosIdx(norm_z.z);
    norm_x = delta_vec;
    G8Vec3_NormalizeInPlace(&norm_x);
    if (norm_x.x < 0)
        desired_yaw = OV_U16(ENEMY_OZETTE_ANGLE_FULL - desired_yaw);
    yaw_gap = OV_U16(OV_U16(desired_yaw - actor->yaw) - OV_U32(yaw_offset));
    turn_ccw = 0;
    if (yaw_gap >= ENEMY_OZETTE_ANGLE_HALF) {
        yaw_gap = OV_U16(ENEMY_OZETTE_ANGLE_FULL - yaw_gap);
        turn_ccw = 1;
    }
    prod = OV_S64(turn_rate) * g_EnemyOzette_SinCosTable[OV025_SINCOS_IDX(OV_U32(yaw_gap) >> 1)];
    scaled_rate = OV_INT(OV_U32((prod + 2048) >> 12) + 4096u);
    prod = OV_S64(scaled_rate) * 182;
    turn_step = OV_U16((prod + 2048) >> 12);
    dt = G8EnemyActor_GetSpeed(actor);
    prod = OV_S64(turn_step) * dt;
    turn_step = OV_U16((prod + 2048) >> 12);
    if (turn_step > yaw_gap)
        turn_step = yaw_gap;
    if (turn_ccw)
        desired_yaw = OV_U16(actor->yaw - turn_step);
    else
        desired_yaw = OV_U16(turn_step + actor->yaw);
    actor->yaw = desired_yaw;
    return yaw_gap;
}
