// FUN_overlay_23__0219a440 - readable. matched: src/ov023/FUN_overlay_23__0219a440.c
/* Allocate and reset the 10-slot Mother orb/blade projectile pool. */
#define OV_SELF_0219A440
#include "psz_ov023.h"

void EnemyTower_MotherOrbPoolInit(unsigned char *actor_obj)
{
    int slot_idx;

    OV_S32_AT(actor_obj, 220) = 10;
    OV_VPTR_AT(actor_obj, 216) = G10_HeapAllocArray(
        10, 40, 0, OV_PTR(EnemyTowerOrbInitFn, OV_U32(g_EnemyTower_MotherOrbCtorThumb)), 0);
    for (slot_idx = 0; slot_idx < OV_S32_AT(actor_obj, 220); slot_idx++)
        EnemyTower_MotherOrbSlotReset(OV023_U8_PTR_AT(actor_obj, 216) + slot_idx * 40);
}
