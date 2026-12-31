// FUN_overlay_23__0219a48c - readable. matched: src/ov023/FUN_overlay_23__0219a48c.c
/* Reset a Mother orb projectile slot to zero vectors and invalid handles. */
#define OV_SELF_0219A48C
#include "psz_ov023.h"

void EnemyTower_MotherOrbSlotReset(unsigned int *orb_slot)
{
    *OV_PTR(EnemyTowerUVec3 *, orb_slot) = *OV_PTR(const EnemyTowerUVec3 *, &g_EnemyTower_ZeroVec3);
    *OV_PTR(EnemyTowerUVec3 *, orb_slot + 3) = *OV_PTR(const EnemyTowerUVec3 *, &g_EnemyTower_ZeroVec3);
    orb_slot[6] = *OV_PTR(unsigned int *, &g_EnemyTower_ZeroFx);
    orb_slot[7] = *OV_PTR(unsigned int *, &g_EnemyTower_InvalidPropHandle);
    orb_slot[8] = *OV_PTR(unsigned int *, &g_EnemyTower_InvalidColliderSlot);
    orb_slot[9] = 0;
}
