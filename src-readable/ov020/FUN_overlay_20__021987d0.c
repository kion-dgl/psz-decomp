// FUN_overlay_20__021987d0 - readable. matched: src/ov020/FUN_overlay_20__021987d0.c
/* Advance flight velocity, pitch/roll banking, yaw steering, and commit actor position. */
#define OV_SELF_021987D0
#include "psz_ov020.h"

void BossReyburn_FlightCtrlUpdate(char *actor_bytes)
{
    char *movement = OV_VPTR_AT(actor_bytes, 212);
    BossReyburnVec3 next_pos;
    unsigned int mode;
    unsigned int air_flag;
    OV020_VEC3_AT(movement, 24) = OV020_VEC3_AT(movement, 12);
    CurveSpline_ScaleVec3InPlace(OV020_PTR_VEC3(OV_CPTR(OV_VPTR_AT(actor_bytes, 212)) + 12), &g_BossReyburn_FlightVelDragFx);
    BossReyburn_FlightUpdateVelocity(actor_bytes);
    BossReyburn_FlightUpdatePitchRoll(actor_bytes);
    BossReyburn_FlightUpdateYaw(actor_bytes);
    mode = OV_S32_AT(OV020_VOL_CPTR_AT(actor_bytes, 212), 4) != 0;
    if (mode) {
        BossReyburnVec3 step_pos;
        movement = OV020_VOL_CPTR_AT(actor_bytes, 212);
        G10_Vec3AddInPlace(OV020_PTR_VEC3(movement + 52), OV020_PTR_VEC3(movement + 12));
        movement = OV020_VOL_CPTR_AT(actor_bytes, 212);
        G10_Vec3Add(&step_pos, OV020_PTR_VEC3(movement + 52), OV020_PTR_VEC3(movement + 64));
        next_pos = step_pos;
    } else {
        BossReyburnVec3 step_pos;
        G10_Vec3Add(&step_pos, OV020_PTR_VEC3(actor_bytes + 56), OV020_PTR_VEC3(OV020_VOL_CPTR_AT(actor_bytes, 212) + 12));
        next_pos = step_pos;
    }
    air_flag = (OV_U32_AT(actor_bytes, 236) & 16) != 0;
    if (air_flag)
        OV020_VEC3_AT(actor_bytes, 56) = next_pos;
    else
        G8EnemyActor_SetPos(actor_bytes, &next_pos);
}
