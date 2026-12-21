// FUN_overlay_20__0219c1e8 - readable. matched: src/ov020/FUN_overlay_20__0219c1e8.c
/* Release all active fireball collider/effect handles and free the pool array. */
#define OV_SELF_0219C1E8
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_FireballPoolFree(BossReyburnFireballHost *actor_host)
{
    if (actor_host->entries) {
        int slot_idx = 0;
        do {
            BossReyburnFireballRec *slot = &actor_host->entries[slot_idx];
            int is_live = OV_BOOL_TEST(slot->active != 0);
            if (is_live) {
                ColliderPool_ReleaseSlot(actor_host, slot->collider_handle);
                FieldHandleTable_ReleaseEntry(actor_host, slot->effect_handle);
            }
            slot_idx++;
        } while (slot_idx < 6);
        psz_delete_buf(actor_host->entries);
        actor_host->entries = 0;
    }
}

#ifdef __cplusplus
}
#endif
