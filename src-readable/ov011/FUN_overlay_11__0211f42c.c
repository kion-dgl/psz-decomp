// FUN_overlay_11__0211f42c - readable. matched: src/ov011/FUN_overlay_11__0211f42c.c
/* Delete the last entered character if non-empty, or queue keyboard cancellation otherwise. */
#define OV_SELF_0211F42C
#include "psz_ov011.h"

int CharCreate_KbBackspaceOrCancel(CharCreateKb *kb)
{
    if (kb->cursor_pos > 0) {
        kb->pending_action = 1;
        kb->pending_char = 0;
        --kb->cursor_pos;
    } else
        kb->pending_action = 3;
    return 1;
}
