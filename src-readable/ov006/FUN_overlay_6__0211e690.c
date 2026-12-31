// FUN_overlay_6__0211e690 - readable. matched: src/ov006/FUN_overlay_6__0211e690.c
/* Reset a credits line's coordinates, counters, and active state and clear its glyph buffer. */
#define OV_SELF_0211E690
#include "psz_ov006.h"

void EndingCredits_LineReset(int *line_words)
{
    line_words[66] = 0;
    line_words[65] = line_words[66];
    line_words[68] = 0;
    line_words[67] = line_words[68];
    line_words[0] = 0;
    OV_U8_AT(line_words + 69, 0) = 0;
    line_words[70] = 0;
    line_words[71] = 0;
    Mem_FillZeroBytes(line_words + 1, -1, OV006_GLYPH_BUF_BYTES);
}
