// FUN_overlay_14__0211f12c - readable. matched: src/ov014/FUN_overlay_14__0211f12c.c
/* Queue backspace deletion when text is non-empty, or cancel keyboard input when empty. */
#define OV_SELF_0211F12C
#include "psz_ov014.h"

int MainMenu_KbBackspaceOrCancel(MainMenuKb *kb)
{
    if (kb->cursor_pos > 0) {
        kb->pending_action = 1;
        kb->pending_char = 0;
        --kb->cursor_pos;
    } else
        kb->pending_action = 3;
    return 1;
}
