// FUN_overlay_14__0211ef68 - readable. matched: src/ov014/FUN_overlay_14__0211ef68.c
/* Dispatch a press on the currently focused keyboard key (special controls or glyph entry). */
#define OV_SELF_0211EF68
#include "psz_ov014.h"

#ifdef __cplusplus
static inline bool MainMenu_KbIsFullwidth(unsigned int input_mode)
{
    return input_mode == 0 || input_mode == 1 || input_mode == 3;
}

extern "C" {
#endif

int MainMenu_KbPressSelectedKey(MainMenuKb *kb)
{
    int action = 0;
    int key_code = MainMenu_KbGetSelectedKeyCode(kb);
    unsigned int transformed;
    int layout_id;

    switch (key_code) {
    case MAINMENU_KB_KEY_SPACE:
        action = 1;
        kb->pending_char = MainMenu_KbIsFullwidth(kb->input_mode) ? 0x3000 : 0x20;
        if (kb->cursor_pos >= kb->max_len)
            kb->cursor_pos--;
        break;
    case MAINMENU_KB_KEY_BACKSPACE:
        if (kb->cursor_pos > 0) {
            action = 1;
            kb->pending_char = 0;
            kb->cursor_pos--;
        }
        break;
    case MAINMENU_KB_KEY_DAKUTEN:
        if (kb->cursor_pos > 0) {
            transformed = MainMenu_KbTransformChar(kb, kb->pending_char, 0, 2);
            if (transformed != kb->pending_char) {
                kb->pending_char = transformed;
                kb->cursor_pos--;
                action = 1;
            }
        }
        break;
    case MAINMENU_KB_KEY_HANDAKUTEN:
        if (kb->cursor_pos > 0) {
            transformed = MainMenu_KbTransformChar(kb, kb->pending_char, 0, 3);
            if (transformed != kb->pending_char) {
                kb->pending_char = transformed;
                kb->cursor_pos--;
                action = 1;
            }
        }
        break;
    case MAINMENU_KB_KEY_SHIFT:
        layout_id = MainMenu_KbGetLayoutId(kb);
        if (layout_id == 2 || layout_id == 4) {
            MainMenuKbPageEntry *entry = &kb->page_entries[kb->active_page];
            action = 4;
            if (entry->variant_idx == 0)
                entry->variant_idx = 1;
            else if (entry->variant_idx == 1)
                entry->variant_idx = 0;
        } else if (layout_id == 0 || layout_id == 1) {
            transformed = MainMenu_KbTransformChar(kb, kb->pending_char, 0, 1);
            if (transformed != kb->pending_char) {
                kb->pending_char = transformed;
                kb->cursor_pos--;
                action = 1;
            }
        }
        break;
    case MAINMENU_KB_KEY_CONFIRM:
        if (MainMenu_KbHasNonSpaceChar(kb))
            action = 2;
        break;
    case MAINMENU_KB_KEY_CANCEL:
        action = 3;
        break;
    case MAINMENU_KB_KEY_NONE:
        break;
    default:
        action = 1;
        kb->pending_char = MainMenu_KbCharTableGetGlyph(MainMenu_KbGetActiveCharTable(kb, -1), key_code);
        if (kb->cursor_pos >= kb->max_len)
            kb->cursor_pos--;
        break;
    }
    kb->pending_action = action;
    if (action)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
