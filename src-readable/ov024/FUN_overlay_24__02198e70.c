// FUN_overlay_24__02198e70 - readable. matched: src/ov024/FUN_overlay_24__02198e70.c
/* Rotate the Snake yaw toward a target position clamped by frame-scaled turn speed. */
#define OV_SELF_02198E70
#define OV024_ARM_ACOS
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned short EnemyGurhacia_SnakeActor_TurnToward(EnemyGurhaciaActorCommon *actor,
                                                   const EnemyGurhaciaCppVec *target,
                                                   unsigned int turn_speed,
                                                   unsigned int yaw_offset)
{
    EnemyGurhaciaCppVec cur_pos = *OV_PTR(EnemyGurhaciaCppVec *, &actor->pos);
    EnemyGurhaciaCppVec delta(target->x - cur_pos.x, target->y - cur_pos.y, target->z - cur_pos.z);
    unsigned short desired = FX_AcosIdx(Vec3Fx_CopyNormalize(delta).z_val());
    if (Vec3Fx_CopyNormalize(delta).x_val() < 0)
        desired = OV_U16(ENEMY_GURHACIA_ANGLE_FULL - desired);
    unsigned short ang_delta = OV_U16(desired - actor->yaw);
    ang_delta = OV_U16(ang_delta - yaw_offset);
    int turn_left = 0;
    if (ang_delta >= ENEMY_GURHACIA_ANGLE_HALF) {
        ang_delta = OV_U16(ENEMY_GURHACIA_ANGLE_FULL - ang_delta);
        turn_left = 1;
    }
    turn_speed = OV024_FX_MUL_U16(turn_speed, G8EnemyActor_GetSpeed(actor));
    if (turn_speed > ang_delta)
        turn_speed = ang_delta;
    unsigned short next_yaw;
    if (turn_left)
        next_yaw = OV_U16(actor->yaw - turn_speed);
    else
        next_yaw = OV_U16(turn_speed + actor->yaw);
    actor->yaw = next_yaw;
    return next_yaw;
}

#ifdef __cplusplus
}
#endif
