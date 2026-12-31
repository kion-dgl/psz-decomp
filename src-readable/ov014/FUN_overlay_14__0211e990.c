// FUN_overlay_14__0211e990 - readable. matched: src/ov014/FUN_overlay_14__0211e990.c
/* Clear pending keyboard status and optionally wipe the active text buffer and canvas. */
#define OV_SELF_0211E990
#include "psz_ov014.h"

void MainMenu_KbResetInput(MainMenuKb *kb, int clear_text)
{
    int wide_mode = 0;
    int char_idx;

    kb->pending_action = 0;
    kb->close_status = 0;
    if (clear_text) {
        kb->cursor_pos = 0;
        kb->pending_char = 0;
        if (kb->input_mode <= 3u && (MAINMENU_KB_WIDE_MODE_MASK & (1u << kb->input_mode)))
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
