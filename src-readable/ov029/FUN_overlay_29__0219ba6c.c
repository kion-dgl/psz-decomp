// FUN_overlay_29__0219ba6c - readable. matched: src/ov029/FUN_overlay_29__0219ba6c.c
/* Initialize static offsets and speeds for Arkzein missiles and homing orb. */
#define OV_SELF_0219BA6C
#include "psz_ov029.h"

void EnemyArca_InitArkzeinProjectileParams(void)
{
    vec3_set(&g_EnemyArca_ArkzeinOrbSpawnOffset, 0, 0x333, 0);
    vec3_set(&g_EnemyArca_ArkzeinOrbFxOffset, 0, 0x600, -0x800);
    Upper4_StaticFxParam_Init(&g_EnemyArca_ArkzeinMissileSpeed, 0x222u);
    Upper4_StaticFxParam_Init(g_EnemyArca_ArkzeinProjSpeeds, 0x333u);
}
