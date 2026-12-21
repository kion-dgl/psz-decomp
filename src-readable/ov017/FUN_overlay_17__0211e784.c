// FUN_overlay_17__0211e784 - readable. matched: src/ov017/FUN_overlay_17__0211e784.c
/* Destroy the StorySprite stored at slot_idx via its deleting destructor and clear the slot. */
#define OV_SELF_0211E784
#define OV17_SLOT_TABLE_TYPED
#include "psz_ov017.h"

void StorySpritePool_DestroyEntry(unsigned int slot_idx)
{
    if (slot_idx < 32) {
        StorySpriteHandle *entry = g_StorySprite_SlotTable.slots[slot_idx];
        if (entry) {
            if (entry)
                entry->vtable[1](entry);
            g_StorySprite_SlotTable.slots[slot_idx] = 0;
        }
    }
}
