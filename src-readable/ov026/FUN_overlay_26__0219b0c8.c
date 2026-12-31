// FUN_overlay_26__0219b0c8 - readable. matched: src/ov026/FUN_overlay_26__0219b0c8.c
/* Initialize Reyhound lunge static fixed-point parameters. */
#define OV_SELF_0219B0C8
#include "psz_ov026.h"

void EnemyRioh_StaticInit_ReyhoundLungeParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyRioh_ReyhoundLungeMoveSpeed, 0x2abu);
    Upper4_StaticFxParam_Init(g_EnemyRioh_ReyhoundLungeSteerSpeed, 0x800u);
}
