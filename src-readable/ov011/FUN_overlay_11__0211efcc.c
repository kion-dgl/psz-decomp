// FUN_overlay_11__0211efcc - readable. matched: src/ov011/FUN_overlay_11__0211efcc.c
/* Apply pending keyboard actions (character commit, confirm, cancel) and render one frame. */
#define OV_SELF_0211EFCC
#include "psz_ov011.h"

int CharCreate_KbUpdate(CharCreateKb *kb)
{
    if (OV011_IS_ZERO_ENUM(kb->close_status)) {
        switch (kb->pending_action) {
        case 1: {
            int wide_mode = 0;
            if (kb->input_mode <= 3u && ((1u << kb->input_mode) & CHARCREATE_KB_WIDE_MODE_MASK))
                wide_mode = 1;
            if (wide_mode == 0) {
                int pos = kb->cursor_pos;
                if (pos >= 0 && pos < kb->max_len) {
                    kb->ascii_buf[pos] = OV_S8(kb->pending_char);
                    if (kb->pending_char)
                        kb->cursor_pos = OV_S16(kb->cursor_pos + 1);
                }
            } else {
                int pos = kb->cursor_pos;
                if (pos >= 0 && pos < kb->max_len) {
                    kb->wide_buf[pos] = kb->pending_char;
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
    CharCreate_KbRender(kb);
    kb->pending_action = 0;
    if (OV011_IS_ZERO_ENUM(kb->close_status))
        return 1;
    return 0;
}
