// FUN_overlay_16__02120cd8 - readable. matched: src/ov016/FUN_overlay_16__02120cd8.c
/* Draw a null-terminated credits text line one character at a time at 6-pixel horizontal spacing. */
#define OV_SELF_02120CD8
#include "psz_ov016.h"

void MovieCredits_DrawLine(void *text_box, signed char *line_text, int start_x, int start_y)
{
    int char_idx;
    signed char glyph_buf[2];
    for (char_idx = 0; line_text[char_idx]; char_idx++) {
        FbMem_ZeroBytes(glyph_buf, 2);
        glyph_buf[0] = line_text[char_idx];
        TextLayer_DrawControlStr(text_box, glyph_buf, start_x + 6 * char_idx, start_y, 1);
    }
}
