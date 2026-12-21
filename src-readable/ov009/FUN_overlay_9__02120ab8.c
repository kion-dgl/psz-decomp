// FUN_overlay_9__02120ab8 - readable. matched: src/ov009/FUN_overlay_9__02120ab8.c
/* Compute the sprite glyph ID for area index [1, 8] offset by base_glyph, or 0xFFFF if invalid. */
#define OV_SELF_02120AB8
#include "psz_ov009.h"

unsigned int OptionMenu_FilterMenuGetAreaSpriteId(void *menu, int area_idx, unsigned int base_glyph)
{
    if (area_idx >= 1 && area_idx <= 8)
        return OV_U16(base_glyph + g_OptionMenu_AreaSpriteBaseIds[area_idx - 1]);
    return 0xffff;
}
