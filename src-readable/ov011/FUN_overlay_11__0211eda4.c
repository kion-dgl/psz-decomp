// FUN_overlay_11__0211eda4 - readable. matched: src/ov011/FUN_overlay_11__0211eda4.c
/* Load an initial ASCII string into the narrow keyboard buffer and redraw the text canvas. */
#define OV_SELF_0211EDA4
#include "psz_ov011.h"

void CharCreate_KbSetAsciiText(CharCreateKb *kb, signed char *src_text, int max_chars)
{
    int wide_mode = kb->input_mode <= 3u && ((1u << kb->input_mode) & CHARCREATE_KB_WIDE_MODE_MASK);
    if (wide_mode)
        return;
    if (!src_text || !kb->ascii_buf)
        return;
    if (max_chars >= kb->max_len)
        max_chars = kb->max_len;
    kb->cursor_pos = 0;
    while (kb->cursor_pos < max_chars) {
        signed char ch = src_text[kb->cursor_pos];
        if (ch == 0)
            break;
        kb->ascii_buf[kb->cursor_pos] = ch;
        kb->cursor_pos++;
    }
    TextBoxCanvas_ClearSurface(kb->text_canvas, 0);
    TextLayer_DrawControlStr(kb->text_canvas, kb->ascii_buf, 8, 0, 2);
}
