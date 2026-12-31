// FUN_overlay_25__0219838c - readable. matched: src/ov025/FUN_overlay_25__0219838c.c
/* Advance the Roc actor forward along its yaw at current glide speed and decelerate toward minimum speed. */
#define OV_SELF_0219838C
#include "psz_ov025.h"

void EnemyOzette_RocStepGlide(EnemyOzetteRocActor *actor)
{
    EnemyOzetteVec3 next_pos;
    EnemyOzetteVec3 *cur_pos;
    int delta, distance, deceleration, trig_idx, below_min;
    long long dist64, step_x, step_z;

    delta = G8EnemyActor_GetSpeed(actor);
    trig_idx = OV025_SINCOS_IDX(actor->yaw);
    Fx32_MulToDst(&distance, &actor->move_speed, &delta);
    dist64 = distance;
    cur_pos = &actor->pos;
    {
        int sin_val = g_EnemyOzette_SinCosTable[trig_idx];
        step_x = OV_S64(sin_val) * dist64;
    }
    {
        int cos_val = g_EnemyOzette_SinCosTable[trig_idx + 1];
        step_z = OV_S64(cos_val) * dist64;
    }
    vec3_set(&next_pos,
             actor->pos.x + OV025_FX_ROUND_SHIFT(step_x),
             cur_pos->y,
             cur_pos->z + OV025_FX_ROUND_SHIFT(step_z));
    G8EnemyActor_SetPos(actor, &next_pos);
    Fx32_MulToDst(&deceleration, &g_EnemyOzette_RocDecelRate, &delta);
    actor->move_speed -= deceleration;
    if (OV025_VOLATILE_S32(g_EnemyOzette_RocMinSpeed) > actor->move_speed)
        below_min = 1;
    else
        below_min = 0;
    if (below_min)
        actor->move_speed = OV025_VOLATILE_S32(g_EnemyOzette_RocMinSpeed);
}
