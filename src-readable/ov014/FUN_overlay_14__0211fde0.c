// FUN_overlay_14__0211fde0 - readable. matched: src/ov014/FUN_overlay_14__0211fde0.c
/* Construct a character lookup table descriptor with glyph pointer and entry count. */
#define OV_SELF_0211FDE0
#include "psz_ov014.h"

MainMenuKbCharTable *MainMenu_KbCharTableCtor(MainMenuKbCharTable *table, int count, unsigned short *glyphs)
{
    table->glyphs = glyphs;
    table->count = count;
    return table;
}
