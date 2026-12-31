// FUN_overlay_25__02199ca4 - readable. matched: src/ov025/FUN_overlay_25__02199ca4.c
/* Reset the Frog actor's hop velocity vector to zero. */
#define OV_SELF_02199CA4
#include "psz_ov025.h"

void EnemyOzette_FrogResetHopVel(EnemyOzetteFrogActor *actor)
{
    actor->hop_vel = g_EnemyOzette_ZeroVec3.value;
}
