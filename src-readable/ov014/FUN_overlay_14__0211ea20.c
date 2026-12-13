// FUN_overlay_14__0211ea20 - readable. matched: src/ov014/FUN_overlay_14__0211ea20.c
/* Copy an initial UTF-16 string into the keyboard wide buffer and redraw the text canvas. */
#define OV_SELF_0211EA20
#include "psz_ov014.h"

void MainMenu_KbSetWideText(MainMenuKb *kb, unsigned short *src_text, int max_chars)
{
    int wide_mode = kb->input_mode <= 3u && ((1u << kb->input_mode) & MAINMENU_KB_WIDE_MODE_MASK);
    if (!wide_mode)
        return;
    if (!src_text || !kb->wide_buf)
        return;
    if (max_chars >= kb->max_len)
        max_chars = kb->max_len;
    kb->cursor_pos = 0;
    while (kb->cursor_pos < max_chars) {
        unsigned short glyph = src_text[kb->cursor_pos];
        if (glyph == 0)
            break;
        kb->wide_buf[kb->cursor_pos] = glyph;
        kb->cursor_pos++;
    }
    TextBoxCanvas_ClearSurface(kb->text_canvas, 0);
    TextLayer_DrawWideStr(kb->text_canvas, kb->wide_buf, 8, 0, 2);
}
