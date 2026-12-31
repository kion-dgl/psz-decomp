// FUN_overlay_28__02198280 - readable. matched: src/ov028/FUN_overlay_28__02198280.c
/* Orient Pobomma and compute per-frame hop velocity toward target or random heading. */
#define OV_SELF_02198280
#include "psz_ov028.h"

void EnemyParu_PobommaPrepareHop(EnemyParuPobommaActor *actor, int hop_mode)
{
    void *ai_ctrl = actor->ai_ctrl;
    unsigned short heading;
    int speed_delta, hop_scale, step_rate, frame_span;

    G8EnemyActor_GetForward(actor, &actor->hop_vel);
    heading = actor->yaw;
    if (hop_mode == 2) {
        unsigned short rand_offset = OV_U16(OV_U16(FieldRand_Mod(ENEMY_PARU_ANGLE_HOP_SPREAD)) - ENEMY_PARU_ANGLE_HOP_HALF_SPREAD);
        heading = OV_U16(heading + rand_offset);
        Math_RotateVecY(&actor->hop_vel, rand_offset);
    } else {
        EnemyParuVec3 tgt_pos;
        if (EnemyParu_PobommaAiGetTargetPos(ai_ctrl, &tgt_pos)) {
            EnemyParuVec3 cur_pos = actor->pos;
            EnemyParuVec3 to_tgt;
            G10_Vec3Sub(&to_tgt, &tgt_pos, &cur_pos);
            actor->hop_vel = to_tgt;
            G8Vec3_NormalizeInPlace(&actor->hop_vel);
            heading = AT1_FX_Atan2Idx(actor->hop_vel.x, actor->hop_vel.z);
        }
    }
    actor->yaw = heading;
    speed_delta = G8EnemyActor_GetSpeed(actor);
    frame_span = OV_S32(OV028_SUB_U32(g_EnemyParu_PobommaParams[6], g_EnemyParu_PobommaParams[0]));
    Fx32_DivPtr(&step_rate, &g_EnemyParu_PobommaHopDist, &frame_span);
    Fx32_MulToDst(&hop_scale, &step_rate, &speed_delta);
    G8Vec3_ScaleFixed(&actor->hop_vel, hop_scale);
}
