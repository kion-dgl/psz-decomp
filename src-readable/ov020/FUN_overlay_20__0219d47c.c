// FUN_overlay_20__0219d47c - readable. matched: src/ov020/FUN_overlay_20__0219d47c.c
/* Release all active flame pillar handles and free the hazard pool array. */
#define OV_SELF_0219D47C
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_FlamePillarPoolFree(BossReyburnFlameHost *actor_host)
{
    if (actor_host->entries) {
        int invalid_handle = g_BossReyburn_InvalidHandleA;
        int slot_idx = 0;
        do {
            BossReyburnFlameSlot *slot = &actor_host->entries[slot_idx];
            if (OV_BOOL_TEST(slot->effect_handle != invalid_handle)) {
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
