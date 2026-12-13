// FUN_overlay_24__021990d0 - readable. matched: src/ov024/FUN_overlay_24__021990d0.c
/* Start a 15-frame decaying recoil slide on the Lion actor. */
#define OV_SELF_021990D0
#include "psz_ov024.h"

void EnemyGurhacia_LionActor_StartRecoil(EnemyGurhaciaLionActor *actor,
                                         const EnemyGurhaciaVec3 *vel)
{
    actor->recoil_vel = *vel;
    actor->recoil_timer = 15;
}
