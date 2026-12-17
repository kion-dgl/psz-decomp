// FUN_overlay_27__02199bec - readable. matched: src/ov027/FUN_overlay_27__02199bec.c
/* Turn the Mole actor toward a target by a fixed step and return 1 when aligned. */
#define OV_SELF_02199BEC
#define OV027_VEC_VAL_API
#define OV027_ARM_MATH_PRAGMA
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyMakara_MoleTurnTowardFixed(EnemyMakaraActorCpp *actor, const EnemyMakaraVec3Cpp *target)
{
    int aligned = 0;
    const EnemyMakaraVec3Cpp &origin = actor->get_pos();
    const EnemyMakaraVec3Cpp &delta = G10_Vec3Sub(*target, origin);
    unsigned short desired_yaw = FX_AcosIdx(Vec3Fx_CopyNormalize(delta).z_val());
    if (Vec3Fx_CopyNormalize(delta).x_val() < 0)
        desired_yaw = OV_U16(ENEMY_MAKARA_ANGLE_FULL - desired_yaw);
    unsigned short gap = OV_U16(desired_yaw - actor->yaw);
    int turn_cw = 0;
    if (gap >= ENEMY_MAKARA_ANGLE_HALF) {
        gap = OV_U16(ENEMY_MAKARA_ANGLE_FULL - gap);
        turn_cw = 1;
    }
    unsigned short max_step = 0x0e38;
    if (gap < max_step) {
        max_step = gap;
        aligned = 1;
    }
    unsigned short updated_yaw;
    if (turn_cw)
        updated_yaw = OV_U16(actor->yaw - max_step);
    else
        updated_yaw = OV_U16(max_step + actor->yaw);
    actor->yaw = updated_yaw;
    return aligned;
}

#ifdef __cplusplus
}
#endif
