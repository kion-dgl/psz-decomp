// FUN_overlay_11__0211ec8c - readable. matched: src/ov011/FUN_overlay_11__0211ec8c.c
/* Reset keyboard action and close status, optionally clearing the text buffer and canvas. */
#define OV_SELF_0211EC8C
#include "psz_ov011.h"

void CharCreate_KbResetInput(CharCreateKb *kb, int clear_text)
{
    int wide_mode = 0;
    int char_idx;

    kb->pending_action = 0;
    kb->close_status = 0;
    if (clear_text) {
        kb->cursor_pos = 0;
        kb->pending_char = 0;
        if (kb->input_mode <= 3u && (CHARCREATE_KB_WIDE_MODE_MASK & (1u << kb->input_mode)))
            wide_mode = 1;
        if (!wide_mode) {
            if (kb->ascii_buf) {
                for (char_idx = 0; char_idx < kb->max_len; char_idx++)
                    kb->ascii_buf[char_idx] = 0;
            }
        } else {
            if (kb->wide_buf) {
                for (char_idx = 0; char_idx < kb->max_len; char_idx++)
                    kb->wide_buf[char_idx] = 0;
            }
        }
        TextBoxCanvas_ClearSurface(kb->text_canvas, 0);
    }
}
