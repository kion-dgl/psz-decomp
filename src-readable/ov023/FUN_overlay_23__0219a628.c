// FUN_overlay_23__0219a628 - readable. matched: src/ov023/FUN_overlay_23__0219a628.c
/* Find and return the first inactive slot in the Mother orb pool. */
#define OV_SELF_0219A628
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void *EnemyTower_MotherOrbPoolAlloc(EnemyTowerOrbMgr *orb_mgr)
{
    for (int slot_idx = 0; slot_idx < orb_mgr->count; slot_idx++) {
        EnemyTowerOrbRec *orb_slot = &orb_mgr->recs[slot_idx];
        int is_active = OV_BOOL_TEST(orb_slot->flags & 1);
        if (!is_active)
            return orb_slot;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
