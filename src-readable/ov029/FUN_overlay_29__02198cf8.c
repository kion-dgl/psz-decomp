// FUN_overlay_29__02198cf8 - readable. matched: src/ov029/FUN_overlay_29__02198cf8.c
/* Rotate Finjer yaw toward a world target position clamped by angular speed. */
#define OV_SELF_02198CF8
#define OV029_VEC3_NORMALIZE_RETVAL
#define OV029_ARM_ACOS_PRAGMA
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned short EnemyArca_FinjerTurnToward(EnemyArcaFinjerActor *actor, const EnemyArcaVec3Cpp *target, unsigned int turn_speed, unsigned int yaw_offset)
{
    EnemyArcaVec3Cpp origin = *OV_PTR(const EnemyArcaVec3Cpp *, &actor->pos);
    EnemyArcaVec3Cpp diff;
    vec3_set(&diff, target->x - origin.x, target->y - origin.y, target->z - origin.z);
    unsigned short desired = FX_AcosIdx(Vec3Fx_CopyNormalize(diff).z_val());
    if (Vec3Fx_CopyNormalize(diff).x_val() < 0)
        desired = OV_U16(ENEMY_ARCA_ANGLE_FULL - desired);
    unsigned short delta = OV_U16(desired - actor->yaw);
    delta = OV_U16(delta - yaw_offset);
    int turn_left = 0;
    if (delta >= ENEMY_ARCA_ANGLE_HALF) {
        delta = OV_U16(ENEMY_ARCA_ANGLE_FULL - delta);
        turn_left = 1;
    }
    turn_speed = OV029_FX_MUL_U16(turn_speed, G8EnemyActor_GetSpeed(actor));
    if (turn_speed > delta)
        turn_speed = delta;
    unsigned short next_yaw;
    if (turn_left)
        next_yaw = actor->yaw - turn_speed;
    else
        next_yaw = turn_speed + actor->yaw;
    actor->yaw = next_yaw;
    return next_yaw;
}

#ifdef __cplusplus
}
#endif
