// FUN_overlay_26__02198824 - readable. matched: src/ov026/FUN_overlay_26__02198824.c
/* Turn the Usanny actor toward a target position plus an offset, clamped by speed. */
#define OV_SELF_02198824
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned short EnemyRioh_UsannyTurnToward(EnemyRiohActorCpp *actor, const EnemyRiohVec3Cpp *target, unsigned int turn_speed, unsigned int offset)
{
    EnemyRiohVec3Cpp position = actor->pos;
    EnemyRiohVec3Cpp difference;
    vec3_set(&difference, target->x - position.x, target->y - position.y, target->z - position.z);
    unsigned short angle = FX_AcosIdx(Vec3Fx_CopyNormalize(difference).z_val());
    if (Vec3Fx_CopyNormalize(difference).x_val() < 0)
        angle = OV_U16(ENEMY_RIOH_ANGLE_FULL - angle);
    unsigned short delta = OV_U16(angle - actor->yaw);
    delta = OV_U16(delta - offset);
    int reverse = 0;
    if (delta >= ENEMY_RIOH_ANGLE_HALF) {
        delta = OV_U16(ENEMY_RIOH_ANGLE_FULL - delta);
        reverse = 1;
    }
    turn_speed = OV026_FX_MUL_U16(turn_speed, G8EnemyActor_GetSpeed(actor));
    if (turn_speed > delta)
        turn_speed = delta;
    unsigned short new_yaw;
    if (reverse)
        new_yaw = actor->yaw - turn_speed;
    else
        new_yaw = turn_speed + actor->yaw;
    actor->yaw = new_yaw;
    return new_yaw;
}

#ifdef __cplusplus
}
#endif
