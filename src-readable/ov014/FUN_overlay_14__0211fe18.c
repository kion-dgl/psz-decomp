// FUN_overlay_14__0211fe18 - readable. matched: src/ov014/FUN_overlay_14__0211fe18.c
/* Linearly search the character lookup table for target_glyph and return its index or -1. */
#define OV_SELF_0211FE18
#include "psz_ov014.h"

#ifdef __cplusplus
extern "C" {
#endif

int MainMenu_KbCharTableFind(MainMenuKbCharTable *table, unsigned short target_glyph)
{
    int found_idx = -1;
    if (table->glyphs) {
        for (int idx = 0; idx < table->count; idx++) {
            if (table->glyphs[idx] == target_glyph) {
                found_idx = idx;
                break;
            }
        }
    }
    return found_idx;
}

#ifdef __cplusplus
}
#endif
