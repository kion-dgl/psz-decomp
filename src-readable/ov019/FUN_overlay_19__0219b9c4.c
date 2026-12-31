// FUN_overlay_19__0219b9c4 - readable. matched: src/ov019/FUN_overlay_19__0219b9c4.c
/* Spawn the four even-indexed perimeter crystals (slots 0, 2, 4, 6) evenly spaced around the arena. */
#define OV_SELF_0219B9C4
#include "psz_ov019.h"

void BossDarkFalz_CrystalSummonSpawnEven(int *state)
{
    int *actor = OV_PTR(int *, state[1]);
    BossDarkFalzVec3 spawn_pos;
    int slot_idx;

    actor[97] = 1;
    spawn_pos = OV_PTR_AT(BossDarkFalzVec3, actor, 56);
    for (slot_idx = 0; slot_idx < DF_CRYSTAL_RING_COUNT; slot_idx++) {
        if (slot_idx % 2 == 0 && BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
            unsigned short yaw_angle = (slot_idx << 16) / DF_CRYSTAL_RING_COUNT;
            void *crystal = psz_new(80);
            if (crystal)
                crystal = BossDarkFalz_CrystalCtor(crystal, &spawn_pos, yaw_angle, slot_idx);
            BossDarkFalz_AddSubObj(actor, crystal);
        }
    }
}
