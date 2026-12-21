// FUN_overlay_23__0219a4d8 - readable. matched: src/ov023/FUN_overlay_23__0219a4d8.c
/* Step active Mother orbs, update colliders, and expire spent slots. */
#define OV_SELF_0219A4D8
#include "psz_ov023.h"

void EnemyTower_MotherOrbPoolUpdate(char *actor_obj)
{
    unsigned int step_dt = G8EnemyActor_GetSpeed(actor_obj);
    int invalid_col = g_EnemyTower_InvalidColliderSlot;
    int slot_idx;

    for (slot_idx = 0; slot_idx < OV_S32_AT(actor_obj, 220); slot_idx++) {
        unsigned int *orb_rec = OV_PTR(unsigned int *, OV023_CHAR_PTR_AT(actor_obj, 216) + 40 * slot_idx);
        unsigned int is_active = ((orb_rec[9] & 1) != 0);
        if (is_active) {
            unsigned int is_expired;
            orb_rec[3] += orb_rec[0];
            orb_rec[4] += orb_rec[1];
            orb_rec[5] += orb_rec[2];
            orb_rec[6] += step_dt;
            if (OV_S32(orb_rec[4]) <= 0 || (is_expired = (OV_S32(orb_rec[6]) >= g_EnemyTower_MotherOrbParams[2]), is_expired)) {
                FieldHandleTable_ReleaseEntry(actor_obj, orb_rec[7]);
                ColliderPool_ReleaseSlot(actor_obj, orb_rec[8]);
                EnemyTower_MotherOrbSlotReset(orb_rec);
            } else {
                char *prop_obj = OV_PTR(char *, HandleTable_ResolveObject(actor_obj, orb_rec[7]));
                unsigned int is_near;
                if (prop_obj)
                    OV023_VEC3U_AT(prop_obj, 92) = *OV_PTR(EnemyTowerUVec3 *, orb_rec + 3);
                is_near = (OV_S32(orb_rec[4]) <= g_EnemyTower_MotherOrbParams[0]);
                if (is_near) {
                    if (OV_S32(orb_rec[8]) == invalid_col)
                        orb_rec[8] = EffectPool_AllocSlot(actor_obj, 3, 0, 0);
                    ColliderPool_SetSlotPos(actor_obj, orb_rec[8], OV_PTR(EnemyTowerUVec3 *, orb_rec + 3));
                } else if (OV_S32(orb_rec[8]) != invalid_col) {
                    ColliderPool_ReleaseSlot(actor_obj, orb_rec[8]);
                    orb_rec[8] = invalid_col;
                }
            }
        }
    }
}
