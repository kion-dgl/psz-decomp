// FUN_overlay_19__0219a504 - readable. matched: src/ov019/FUN_overlay_19__0219a504.c
/* Reflect an orbiting orb's XZ velocity vector across an arena wall normal when approaching the boundary. */
#define OV_SELF_0219A504
#define OV019_ARM_ATAN2
#include "psz_ov019.h"

int BossDarkFalz_OrbitOrbReflectDir(void *orb, BossDarkFalzVec3 *out_vel, const BossDarkFalzVec3 *in_vel, const BossDarkFalzVec3 *normal)
{
    BossDarkFalzVec3 flat_vel, flat_norm;
    unsigned int angle_diff;
    unsigned short wall_tangent;

    flat_vel = *in_vel;
    flat_vel.y = 0;
    flat_norm = *normal;
    flat_norm.y = 0;
    if (Arm_VecDotV5(&flat_vel, &flat_norm) >= 0) {
        *out_vel = *in_vel;
        return 0;
    }
    wall_tangent = OV_U16(AT1_FX_Atan2Idx(normal->x, normal->z) + 49152);
    angle_diff = OV_U16(AT1_FX_Atan2Idx(in_vel->x, in_vel->z) - wall_tangent);
    if (angle_diff >= DF_YAW_HALF_TURN)
        angle_diff = DF_YAW_FULL_TURN - angle_diff;
    {
        BossDarkFalzVec3 reflected = *in_vel;
        Math_RotateVecY(&reflected, OV_U16(angle_diff * 2));
        *out_vel = reflected;
    }
    return 1;
}
