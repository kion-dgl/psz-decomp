// FUN_overlay_31__0219b78c - readable. matched: src/ov031/FUN_overlay_31__0219b78c.c
/* Step Mother Core's world position toward a target point at the given fixed-point speed. */
#define OV031_ARM_CALL_VECLEN
#define OV_SELF_0219B78C
#include "psz_ov031.h"

void BossMother_CoreMoveTowardPos(BossMotherCoreActor *core, void *target_pos, int *speed_ptr)
{
    BossMotherMoveTowardFrame frame;

    frame.delta = G8EnemyActor_GetSpeed(core);
    Fx32_MulToDst(&frame.step, speed_ptr, &frame.delta);
    G10_Vec3Sub(&frame.difference, target_pos, &core->pos);
    frame.length = VecFx32_LengthV5(&frame.difference);
    if (OV031_IS_TRUE(frame.step < frame.length)) {
        Fx32_InvPtr(&frame.reciprocal, &frame.length);
        BossMother_Vec3ScaleFx(&frame.scaled, &frame.difference, &frame.reciprocal);
        CurveSpline_ScaleVec3InPlace(&frame.scaled, &frame.step);
        G10_Vec3Add(&frame.sum, &core->pos, &frame.scaled);
        core->pos = frame.sum;
    } else
        core->pos = *OV_PTR(BossMotherVec3 *, target_pos);
}
