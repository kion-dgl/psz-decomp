// FUN_overlay_11__0211e914 - readable. matched: src/ov011/FUN_overlay_11__0211e914.c
/* Find the index of a glyph value inside a keyboard character table, or -1 if absent. */
#define OV_SELF_0211E914
#include "psz_ov011.h"

#ifdef __cplusplus
extern "C" {
#endif

int CharCreate_KbCharTableFind(CharCreateKbCharTable *table, unsigned short target_glyph)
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
