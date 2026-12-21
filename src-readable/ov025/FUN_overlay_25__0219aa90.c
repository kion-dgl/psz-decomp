// FUN_overlay_25__0219aa90 - readable. matched: src/ov025/FUN_overlay_25__0219aa90.c
/* Initialize the six Frog hop timing and spit projectile physics fixed-point constants. */
#define OV_SELF_0219AA90
#include "psz_ov025.h"

void EnemyOzette_InitFrogSpitParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyOzette_FrogHopStartFrame, 0x5000u);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_FrogHopEndFrame, 0x19000u);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_FrogHopDist, 0x3000u);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_FrogSpitUpVel, 0x200u);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_FrogSpitSpeed, 0x400u);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_FrogSpitGravity, 0x80u);
}
