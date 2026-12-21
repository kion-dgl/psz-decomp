// FUN_overlay_25__02198cd4 - readable. matched: src/ov025/FUN_overlay_25__02198cd4.c
/* Update Seal sliding lunge movement: steer toward target and step forward along current yaw. */
#define OV_SELF_02198CD4
#include "psz_ov025.h"

void EnemyOzette_SealStepSlide(EnemyOzetteSealActor *actor)
{
    EnemyOzetteSlideFrame frame;
    int trig_idx;

    if (EnemyOzette_SealAiGetTargetPos(actor->ai_ctrl, &frame.target))
        EnemyOzette_SealTurnToward(actor, &frame.target);
    trig_idx = OV025_SINCOS_IDX(actor->yaw);
    frame.direction.x = g_EnemyOzette_SinCosTable[trig_idx];
    frame.direction.y = 0;
    frame.direction.z = g_EnemyOzette_SinCosTable[trig_idx + 1];
    frame.scale = OV025_FX_MUL_U(G8EnemyActor_GetSpeed(actor), 410);
    CurveVec3_ScaleFx32(&frame.step, &frame.direction, &frame.scale);
    {
        EnemyOzetteVec3 *cur_pos = &actor->pos;
        vec3_set(&frame.moved,
                 cur_pos->x + frame.step.x,
                 cur_pos->y + frame.step.y,
                 cur_pos->z + frame.step.z);
    }
    G8EnemyActor_SetPos(actor, &frame.moved);
}
