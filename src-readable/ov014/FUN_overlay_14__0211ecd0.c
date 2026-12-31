// FUN_overlay_14__0211ecd0 - readable. matched: src/ov014/FUN_overlay_14__0211ecd0.c
/* Apply pending character commit/confirm/cancel action, render keyboard, and return 1 while open. */
#define OV_SELF_0211ECD0
#include "psz_ov014.h"

int MainMenu_KbUpdate(MainMenuKb *kb)
{
    if (OV014_IS_ZERO_ENUM(kb->close_status)) {
        switch (kb->pending_action) {
        case 1: {
            int wide_mode = 0;
            if (kb->input_mode <= 3u && ((1u << kb->input_mode) & MAINMENU_KB_WIDE_MODE_MASK))
                wide_mode = 1;
            if (wide_mode == 0) {
                int write_pos = kb->cursor_pos;
                if (write_pos >= 0 && write_pos < kb->max_len) {
                    kb->ascii_buf[write_pos] = OV_U8(kb->pending_char);
                    if (kb->pending_char)
                        kb->cursor_pos = OV_S16(kb->cursor_pos + 1);
                }
            } else {
                int write_pos = kb->cursor_pos;
                if (write_pos >= 0 && write_pos < kb->max_len) {
                    kb->wide_buf[write_pos] = kb->pending_char;
                    if (kb->pending_char)
                        kb->cursor_pos = OV_S16(kb->cursor_pos + 1);
                }
            }
            break;
        }
        case 2:
            kb->close_status = 1;
            break;
        case 3:
            kb->close_status = 2;
            break;
        }
    }
    MainMenu_KbRender(kb);
    kb->pending_action = 0;
    if (OV014_IS_ZERO_ENUM(kb->close_status))
        return 1;
    return 0;
}
