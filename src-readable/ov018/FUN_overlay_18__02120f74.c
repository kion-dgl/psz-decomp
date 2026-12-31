// FUN_overlay_18__02120f74 - readable. matched: src/ov018/FUN_overlay_18__02120f74.c
/* Return the glyph code at the given index in a keyboard character table, or 0 if out of range. */
#define OV_SELF_02120F74
#include "psz_ov018.h"

unsigned int WirelessMenu_KbCharTableGet(WirelessMenuKbCharTable *char_tbl, int glyph_idx)
{
    unsigned short *glyphs = char_tbl->glyphs;
    if (glyphs && glyph_idx >= 0 && glyph_idx < char_tbl->count)
        return glyphs[glyph_idx];
    return 0;
}
