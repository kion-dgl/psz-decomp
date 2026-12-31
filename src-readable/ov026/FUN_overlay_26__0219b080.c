// FUN_overlay_26__0219b080 - readable. matched: src/ov026/FUN_overlay_26__0219b080.c
/* Initialize Reyhound spawn static fixed-point parameters. */
#define OV_SELF_0219B080
#include "psz_ov026.h"

void EnemyRioh_StaticInit_ReyhoundSpawnParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyRioh_ReyhoundSpawnSpeed, 0x222u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_ReyhoundSpawnOffset, 0x3000u);
}
