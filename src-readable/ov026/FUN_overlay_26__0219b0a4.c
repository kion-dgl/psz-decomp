// FUN_overlay_26__0219b0a4 - readable. matched: src/ov026/FUN_overlay_26__0219b0a4.c
/* Initialize Reyhound strafe static fixed-point parameters. */
#define OV_SELF_0219B0A4
#include "psz_ov026.h"

void EnemyRioh_StaticInit_ReyhoundStrafeParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyRioh_ReyhoundStrafeMoveSpeed, 0x333u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_ReyhoundStrafeSteerSpeed, 0x800u);
}
