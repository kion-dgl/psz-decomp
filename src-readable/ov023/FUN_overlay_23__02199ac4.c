// FUN_overlay_23__02199ac4 - readable. matched: src/ov023/FUN_overlay_23__02199ac4.c
/* Update Mother part offsets, event triggers, orb pool, and aiming. */
#define OV_SELF_02199AC4
#include "psz_ov023.h"

void EnemyTower_MotherUpdate(char *actor_obj)
{
    EnemyTowerVec3 bob_offset;
    unsigned int slot_idx;

    OV_U16_AT(actor_obj, 212) += 970;
    {
        int bob_yaw = OV_U16_AT(actor_obj, 212);
        int bob_y = OV023_FX_MUL_I(g_EnemyTower_SinCosTable[OV023_SINCOS_IDX(bob_yaw)], 512) + 512;
        bob_offset.x = 0;
        bob_offset.y = bob_y;
        bob_offset.z = 0;
    }
    ModelPartList_SetPartOffset(actor_obj, 0, &bob_offset);
    for (slot_idx = 0; slot_idx < 4; slot_idx++) {
        int ev_bit = g_EnemyTower_MotherPartOffsetTable[slot_idx];
        if (**OV_PTR(signed char **, OV023_CHAR_PTR_AT(actor_obj, 20)) == 57 && ev_bit != 1 && ev_bit)
            continue;
        if (StageEvent_TestTrackBit(actor_obj, 0, ev_bit)) {
            StageEvent_ClearTrackBit(actor_obj, 0, ev_bit);
            EnemyTower_MotherOrbSpawn(actor_obj, slot_idx);
        }
    }
    EnemyTower_MotherOrbPoolUpdate(actor_obj);
    EnemyTower_MotherAimTargetPos(actor_obj);
}
