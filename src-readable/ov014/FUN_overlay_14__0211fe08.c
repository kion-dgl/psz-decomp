// FUN_overlay_14__0211fe08 - readable. matched: src/ov014/FUN_overlay_14__0211fe08.c
/* Read a glyph codepoint from the character table when index is in 0..49. */
#define OV_SELF_0211FE08
#include "psz_ov014.h"

unsigned int MainMenu_KbCharTableGetGlyph(void *table, unsigned int glyph_idx)
{
    if (glyph_idx <= 49u)
        return MainMenu_KbCharTableGet(table, OV_S32(glyph_idx));
    return 0;
}
