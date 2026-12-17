// FUN_overlay_14__0211fdec - readable. matched: src/ov014/FUN_overlay_14__0211fdec.c
/* Read a halfword glyph from the character table with signed bounds checking. */
#define OV_SELF_0211FDEC
#include "psz_ov014.h"

unsigned int MainMenu_KbCharTableGet(MainMenuKbCharTable *table, int glyph_idx)
{
    unsigned short *glyphs = table->glyphs;
    if (glyphs && glyph_idx >= 0 && glyph_idx < table->count)
        return glyphs[glyph_idx];
    return 0;
}
