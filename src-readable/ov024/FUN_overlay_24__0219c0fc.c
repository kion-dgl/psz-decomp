// FUN_overlay_24__0219c0fc - readable. matched: src/ov024/FUN_overlay_24__0219c0fc.c
/* Initialize the three static Vulture wander speed, accel, and distance parameters. */
#define OV_SELF_0219C0FC
#include "psz_ov024.h"

void EnemyGurhacia_InitVultureWanderParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_VultureWanderMoveSpeed, 0x155u);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_VultureWanderAccelSpeed, 0x4cdu);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_VultureWanderFarDistSq, 0x19000u);
}
