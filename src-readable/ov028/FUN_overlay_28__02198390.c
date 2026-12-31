// FUN_overlay_28__02198390 - readable. matched: src/ov028/FUN_overlay_28__02198390.c
/* Reset Pobomma hop velocity vector to zero. */
#define OV_SELF_02198390
#include "psz_ov028.h"

void EnemyParu_PobommaResetHopVel(EnemyParuPobommaActor *actor)
{
    actor->hop_vel = g_EnemyParu_ZeroVec3;
}
