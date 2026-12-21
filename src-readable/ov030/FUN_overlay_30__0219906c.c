// FUN_overlay_30__0219906c - readable. matched: src/ov030/FUN_overlay_30__0219906c.c
/* Rotate Eulad toward a target world position up to a speed-scaled angular step. */
#define OV_SELF_0219906C
#define OV030_ARM_MATH_PRAGMA
#define OV030_VEC3_NORMALIZE_RETVAL
#include "psz_ov030.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned short EnemyShrine_EuladTurnToward(EnemyShrineActorCpp *actor, const EnemyShrineVec3Cpp *target_pos, unsigned int turn_rate, unsigned int yaw_offset)
{
    EnemyShrineVec3Cpp origin = actor->pos, delta_vec;
    vec3_set(&delta_vec, target_pos->x - origin.x, target_pos->y - origin.y, target_pos->z - origin.z);
    unsigned short desired = FX_AcosIdx(Vec3Fx_CopyNormalize(delta_vec).z_val());
    if (Vec3Fx_CopyNormalize(delta_vec).x_val() < 0)
        desired = OV_U16(ENEMY_SHRINE_ANGLE_FULL - desired);
    unsigned short gap = OV_U16(desired - actor->yaw);
    gap = OV_U16(gap - yaw_offset);
    int turn_neg = 0;
    if (gap >= ENEMY_SHRINE_ANGLE_HALF) {
        gap = OV_U16(ENEMY_SHRINE_ANGLE_FULL - gap);
        turn_neg = 1;
    }
    turn_rate = OV030_FX_MUL_U16(turn_rate, G8EnemyActor_GetSpeed(actor));
    if (turn_rate > gap)
        turn_rate = gap;
    unsigned short next_yaw;
    if (turn_neg)
        next_yaw = actor->yaw - turn_rate;
    else
        next_yaw = turn_rate + actor->yaw;
    actor->yaw = next_yaw;
    return next_yaw;
}

#ifdef __cplusplus
}
#endif
