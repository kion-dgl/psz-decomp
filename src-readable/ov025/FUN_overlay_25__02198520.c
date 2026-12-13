// FUN_overlay_25__02198520 - readable. matched: src/ov025/FUN_overlay_25__02198520.c
/* Steer the Roc actor yaw toward a target position plus angular offset at a frame-scaled turn speed. */
#define OV_SELF_02198520
#define OV025_ARM_ACOS
#include "psz_ov025.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned short EnemyOzette_RocTurnToward(EnemyOzetteRocActor *actor, const EnemyOzetteVec3Cpp *target,
                                         unsigned int turn_speed, unsigned int yaw_offset)
{
    EnemyOzetteVec3Cpp origin = OV_PTR_AT(EnemyOzetteVec3Cpp, actor, 0x38);
    EnemyOzetteVec3Cpp delta_vec;
    vec3_set(&delta_vec, target->x - origin.x, target->y - origin.y, target->z - origin.z);
    unsigned short desired_yaw = FX_AcosIdx(Vec3Fx_CopyNormalize(delta_vec).z_val());
    if (Vec3Fx_CopyNormalize(delta_vec).x_val() < 0)
        desired_yaw = OV_U16(ENEMY_OZETTE_ANGLE_FULL - desired_yaw);
    unsigned short yaw_gap = OV_U16(desired_yaw - actor->yaw);
    yaw_gap = OV_U16(yaw_gap - yaw_offset);
    int turn_ccw = 0;
    if (yaw_gap >= ENEMY_OZETTE_ANGLE_HALF) {
        yaw_gap = OV_U16(ENEMY_OZETTE_ANGLE_FULL - yaw_gap);
        turn_ccw = 1;
    }
    turn_speed = OV025_FX_MUL_U16(turn_speed, G8EnemyActor_GetSpeed(actor));
    if (turn_speed > yaw_gap)
        turn_speed = yaw_gap;
    unsigned short new_yaw;
    if (turn_ccw)
        new_yaw = actor->yaw - turn_speed;
    else
        new_yaw = turn_speed + actor->yaw;
    actor->yaw = new_yaw;
    return new_yaw;
}

#ifdef __cplusplus
}
#endif
