// FUN_overlay_23__0219a5d0 - readable. matched: src/ov023/FUN_overlay_23__0219a5d0.c
/* Release all active Mother orb handles/colliders and free the pool. */
#define OV_SELF_0219A5D0
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_MotherOrbPoolCleanup(EnemyTowerOrbMgr *orb_mgr)
{
    if (orb_mgr->recs) {
        for (int slot_idx = 0; slot_idx < orb_mgr->count; slot_idx++) {
            EnemyTowerOrbRec *orb_slot = &orb_mgr->recs[slot_idx];
            FieldHandleTable_ReleaseEntry(orb_mgr, orb_slot->prop_handle);
            ColliderPool_ReleaseSlot(orb_mgr, orb_slot->col_handle);
            EnemyTower_MotherOrbSlotReset(orb_slot);
        }
        if (orb_mgr->recs) {
            psz_delete_buf(orb_mgr->recs);
            orb_mgr->recs = 0;
        }
    }
}

#ifdef __cplusplus
}
#endif
