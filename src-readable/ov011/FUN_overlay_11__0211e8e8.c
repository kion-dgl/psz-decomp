// FUN_overlay_11__0211e8e8 - readable. matched: src/ov011/FUN_overlay_11__0211e8e8.c
/* Return the glyph entry at the given index in a keyboard character table, or 0 if invalid. */
#define OV_SELF_0211E8E8
#include "psz_ov011.h"

unsigned int CharCreate_KbCharTableGet(CharCreateKbCharTable *table, int glyph_idx)
{
    unsigned short *glyphs = table->glyphs;
    if (glyphs && glyph_idx >= 0 && glyph_idx < table->count)
        return glyphs[glyph_idx];
    return 0;
}
