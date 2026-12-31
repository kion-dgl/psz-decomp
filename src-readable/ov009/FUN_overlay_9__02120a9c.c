// FUN_overlay_9__02120a9c - readable. matched: src/ov009/FUN_overlay_9__02120a9c.c
/* Look up the sprite glyph ID for difficulty index [0, 3), returning 0xFFFF if out of range. */
#define OV_SELF_02120A9C
#include "psz_ov009.h"

unsigned int OptionMenu_FilterMenuGetDiffSpriteId(void *menu, int diff_idx)
{
    if (diff_idx >= 0 && diff_idx < 3)
        return g_OptionMenu_DiffSpriteIds[diff_idx];
    return 0xffff;
}
