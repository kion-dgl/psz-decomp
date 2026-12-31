// FUN_overlay_19__0219a81c - readable. matched: src/ov019/FUN_overlay_19__0219a81c.c
/* Construct a perimeter mirror crystal (category 2) and compute its outward velocity toward the arena ring. */
#define OV_SELF_0219A81C
#include "psz_ov019.h"

typedef struct BossDarkFalzCrystalInitFrame {
    BossDarkFalzVec3 delta;
    BossDarkFalzVec3 dir_unit;
    BossDarkFalzVec3 velocity;
    BossDarkFalzVec3 unit_fwd;
    BossDarkFalzVec3 ring_target;
} BossDarkFalzCrystalInitFrame;

void *BossDarkFalz_CrystalCtor(int *crystal, BossDarkFalzVec3 *spawn_pos, unsigned int yaw_angle, int crystal_slot)
{
    BossDarkFalzCrystalInitFrame frame;

    BossDarkFalz_SubObjBaseCtor(crystal);
    crystal[0] = OV_U32(g_BossDarkFalz_CrystalVtable);
    crystal[12] = -1;
    vec3_set(crystal + 13, 0, 0, 0);
    vec3_set(crystal + 16, 0, 0, 0);
    crystal[19] = 0;
    crystal[2] = DF_SUBOBJ_CAT_CRYSTAL;
    OV_PTR_AT(BossDarkFalzVec3, crystal, 12) = *spawn_pos;
    crystal[4] = g_BossDarkFalz_TuningTable[12];
    OV_U16_AT(crystal, 24) = yaw_angle;
    crystal[10] = crystal_slot;
    crystal[9] = 1;
    frame.unit_fwd.x = 0;
    frame.unit_fwd.y = 0;
    frame.unit_fwd.z = DF_FX_ONE;
    CurveVec3_ScaleFx32(&frame.ring_target, &frame.unit_fwd, &g_BossDarkFalz_CrystalRingRadius);
    Math_RotateVecY(&frame.ring_target, yaw_angle);
    G10_Vec3Sub(&frame.delta, &frame.ring_target, spawn_pos);
    Vec3Fx_CopyNormalize(&frame.dir_unit, &frame.delta);
    CurveVec3_ScaleFx32(&frame.velocity, &frame.dir_unit, &g_BossDarkFalz_CrystalMoveSpeed);
    OV_PTR_AT(BossDarkFalzVec3, crystal, 64) = frame.velocity;
    return crystal;
}
