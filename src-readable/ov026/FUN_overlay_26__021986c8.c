// FUN_overlay_26__021986c8 - readable. matched: src/ov026/FUN_overlay_26__021986c8.c
/* Advance the Usanny actor forward along its current yaw scaled by hop distance and speed. */
#define OV_SELF_021986C8
#include "psz_ov026.h"

void EnemyRioh_UsannyStepForward(EnemyRiohBaseActor *actor)
{
    int delta, distance, rate, denominator;
    EnemyRiohVec3 forward, scaled, unit, target;
    int idx;
    long long step_x, step_y, step_z;

    delta = G8EnemyActor_GetSpeed(actor);
    denominator = g_EnemyRioh_UsannyStepParamsRaw[1] - g_EnemyRioh_UsannyStepParamsRaw[2];
    Fx32_DivPtr(&rate, g_EnemyRioh_UsannyStepDist, &denominator);
    Fx32_MulToDst(&distance, &rate, &delta);
    idx = OV026_SINCOS_IDX(actor->yaw);
    forward.x = g_EnemyRioh_SinCosTable[idx];
    forward.y = 0;
    forward.z = g_EnemyRioh_SinCosTable[idx + 1];
    Vec3Fx_CopyNormalize(&unit, &forward);
    step_x = OV_S64(unit.x) * distance;
    step_y = OV_S64(unit.y) * distance;
    step_z = OV_S64(unit.z) * distance;
    vec3_set(&scaled, OV026_FX_ROUND_SHIFT(step_x), OV026_FX_ROUND_SHIFT(step_y), OV026_FX_ROUND_SHIFT(step_z));
    forward = scaled;
    {
        EnemyRiohVec3 *actor_pos = &actor->pos;
        vec3_set(&target, actor->pos.x + forward.x, actor_pos->y + forward.y, actor_pos->z + forward.z);
    }
    G8EnemyActor_SetPos(actor, &target);
}
