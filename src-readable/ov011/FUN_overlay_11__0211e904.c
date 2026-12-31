// FUN_overlay_11__0211e904 - readable. matched: src/ov011/FUN_overlay_11__0211e904.c
/* Look up a glyph by key code (0..49) in a keyboard character table, returning 0 otherwise. */
#define OV_SELF_0211E904
#include "psz_ov011.h"

unsigned int CharCreate_KbCharTableGetGlyph(CharCreateKbCharTable *table, unsigned int key_code)
{
    if (key_code <= 49u)
        return CharCreate_KbCharTableGet(table, key_code);
    return 0;
}
