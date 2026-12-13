// FUN_overlay_24__021990ec - readable. matched: src/ov024/FUN_overlay_24__021990ec.c
/* Advance the Lion actor's decaying recoil slide by one frame. */
#define OV_SELF_021990EC
#include "psz_ov024.h"

void EnemyGurhacia_LionActor_UpdateRecoil(EnemyGurhaciaLionActor *actor)
{
    EnemyGurhaciaVec3 step_vel;
    int scale;
    if (actor->recoil_timer > 0) {
        step_vel = actor->recoil_vel;
        scale = (actor->recoil_timer << 12) / 15;
        CurveSpline_ScaleVec3InPlace(&step_vel, &scale);
        EnemyGurhacia_LionActor_AddPositionDelta(actor, &step_vel);
        actor->recoil_timer--;
    }
}
