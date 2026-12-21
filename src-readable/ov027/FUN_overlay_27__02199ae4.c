// FUN_overlay_27__02199ae4 - readable. matched: src/ov027/FUN_overlay_27__02199ae4.c
/* Smoothly turn the Mole actor toward a world target position and return the angular gap. */
#define OV_SELF_02199AE4
#define OV027_VEC_VAL_API
#define OV027_VEC_SUB_PTR
#define OV027_ARM_MATH_PRAGMA
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned int EnemyMakara_MoleTurnTowardTarget(EnemyMakaraActorCpp *actor, const EnemyMakaraVec3Cpp *target)
{
    EnemyMakaraVec3Cpp origin = actor->pos;
    EnemyMakaraVec3Cpp delta;
    G10_Vec3Sub(&delta, target, &origin);
    unsigned short desired_yaw = FX_AcosIdx(Vec3Fx_CopyNormalize(delta).z_val());
    if (Vec3Fx_CopyNormalize(delta).x_val() < 0)
        desired_yaw = OV_U16(ENEMY_MAKARA_ANGLE_FULL - desired_yaw);
    unsigned short gap = OV_U16(desired_yaw - actor->yaw);
    int turn_cw = 0;
    if (gap >= ENEMY_MAKARA_ANGLE_HALF) {
        gap = OV_U16(ENEMY_MAKARA_ANGLE_FULL - gap);
        turn_cw = 1;
    }
    int rate = OV027_FX_MUL_I(g_EnemyMakara_SinCosTable[OV027_SINCOS_IDX(OV_U32(gap) >> 1)], 40960) + ENEMY_MAKARA_FX_ONE;
    unsigned short turn_step = OV027_FX_MUL_U16(rate, 182);
    turn_step = OV027_FX_MUL_U16(turn_step, G8EnemyActor_GetSpeed(actor));
    if (turn_step > gap)
        turn_step = gap;
    if (turn_cw)
        desired_yaw = OV_U16(actor->yaw - turn_step);
    else
        desired_yaw = OV_U16(turn_step + actor->yaw);
    actor->yaw = desired_yaw;
    return gap;
}

#ifdef __cplusplus
}
#endif
