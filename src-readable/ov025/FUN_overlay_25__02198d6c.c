// FUN_overlay_25__02198d6c - readable. matched: src/ov025/FUN_overlay_25__02198d6c.c
/* Smoothly turn the Seal actor yaw toward a target using sine-eased angular speed and return the gap. */
#define OV_SELF_02198D6C
#define OV025_ARM_ACOS
#include "psz_ov025.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned int EnemyOzette_SealTurnToward(EnemyOzetteSealActor *actor, const EnemyOzetteVec3Cpp *target)
{
    EnemyOzetteVec3Cpp origin = OV_PTR_AT(EnemyOzetteVec3Cpp, actor, 0x38);
    EnemyOzetteVec3Cpp delta_vec;
    vec3_set(&delta_vec, target->x - origin.x, target->y - origin.y, target->z - origin.z);
    unsigned short desired_yaw = FX_AcosIdx(Vec3Fx_CopyNormalize(delta_vec).z_val());
    if (Vec3Fx_CopyNormalize(delta_vec).x_val() < 0)
        desired_yaw = OV_U16(ENEMY_OZETTE_ANGLE_FULL - desired_yaw);
    unsigned short yaw_gap = OV_U16(desired_yaw - actor->yaw);
    int turn_ccw = 0;
    if (yaw_gap >= ENEMY_OZETTE_ANGLE_HALF) {
        yaw_gap = OV_U16(ENEMY_OZETTE_ANGLE_FULL - yaw_gap);
        turn_ccw = 1;
    }
    int sin_scale = OV025_FX_MUL(g_EnemyOzette_SinCosTable[OV025_SINCOS_IDX(OV_U32(yaw_gap) >> 1)], 0x5000);
    unsigned short turn_step = OV025_FX_MUL_U16(sin_scale, 182);
    turn_step = OV025_FX_MUL_U16(turn_step, G8EnemyActor_GetSpeed(actor));
    if (turn_step > yaw_gap)
        turn_step = yaw_gap;
    if (turn_ccw)
        desired_yaw = OV_U16(actor->yaw - turn_step);
    else
        desired_yaw = OV_U16(turn_step + actor->yaw);
    actor->yaw = desired_yaw;
    return yaw_gap;
}

#ifdef __cplusplus
}
#endif
