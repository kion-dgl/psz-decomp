// FUN_overlay_17__0211e640 - readable. matched: src/ov017/FUN_overlay_17__0211e640.c
/* Clear all 32 entries in the global StorySprite pool table. */
#define OV_SELF_0211E640
#include "psz_ov017.h"

void StorySpritePool_ClearAll(void)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < 32; slot_idx++)
        OV17_U32_SLOT(g_StorySprite_SlotTable, slot_idx) = 0;
}
