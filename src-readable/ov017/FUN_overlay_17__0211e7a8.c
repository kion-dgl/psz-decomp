// FUN_overlay_17__0211e7a8 - readable. matched: src/ov017/FUN_overlay_17__0211e7a8.c
/* Look up a StorySprite pointer by pool slot index, returning null if out of range. */
#define OV_SELF_0211E7A8
#include "psz_ov017.h"

void *StorySpritePool_GetEntry(unsigned int slot_idx)
{
    if (slot_idx >= 32)
        return 0;
    return g_StorySprite_SlotTable[slot_idx];
}
