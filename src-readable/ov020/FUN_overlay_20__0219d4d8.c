// FUN_overlay_20__0219d4d8 - readable. matched: src/ov020/FUN_overlay_20__0219d4d8.c
/* Tick active flame pillar durations, activate/release colliders, and retire expired slots. */
#define OV_SELF_0219D4D8
#include "psz_ov020.h"

void BossReyburn_FlamePillarPoolUpdate(int *actor_words)
{
    int slot_idx;
    for (slot_idx = 0; slot_idx < 6; slot_idx++) {
        int *slot_words = OV_PTR(int *, OV_CPTR(actor_words[55]) + 28 * slot_idx);
        if (OV020_ENUM_RAW(slot_words[1] != g_BossReyburn_InvalidHandleA)) {
            if (!HandleTable_ResolveObject(actor_words, OV020_VOL_S32_AT(slot_words, 1))) {
                ColliderPool_ReleaseSlot(actor_words, slot_words[0]);
                BossReyburn_FlamePillarSlotReset(slot_words);
            } else if (OV020_ENUM_RAW(slot_words[2] > g_BossReyburn_FlamePillarParams[1])) {
                ColliderPool_ReleaseSlot(actor_words, slot_words[0]);
                slot_words[0] = g_BossReyburn_InvalidHandleB;
            } else if (slot_words[0] == g_BossReyburn_InvalidHandleB
                    && OV020_ENUM_RAW(slot_words[2] > g_BossReyburn_FlamePillarParams[2])) {
                int col_type = (slot_words[6] == 0) ? 4 : 5;
                int col_handle = EffectPool_AllocSlot(actor_words, col_type, 0, 0);
                slot_words[0] = col_handle;
                ColliderPool_SetSlotPos(actor_words, col_handle, slot_words + 3);
            }
            slot_words[2] += 4096;
        }
    }
}
