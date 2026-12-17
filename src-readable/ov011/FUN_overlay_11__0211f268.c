// FUN_overlay_11__0211f268 - readable. matched: src/ov011/FUN_overlay_11__0211f268.c
/* Process activation of the currently selected soft keyboard key (glyph, space, backspace, shift, confirm, cancel). */
#define OV_SELF_0211F268
#include "psz_ov011.h"

#ifdef __cplusplus
static inline bool CharCreate_KbIsWideMode(int mode)
{
    return mode == 0 || mode == 1 || mode == 3;
}

extern "C" {
#endif

int CharCreate_KbPressSelectedKey(CharCreateKb *kb)
{
    int action = 0;
    int key_code = OV_S32(CharCreate_KbGetSelectedKeyCode(kb));
    unsigned int transformed;
    int layout_id;

    switch (key_code) {
    case CHARCREATE_KB_KEY_SPACE:
        action = 1;
        kb->pending_char = CharCreate_KbIsWideMode(OV_S32(kb->input_mode)) ? 0x3000 : 0x20;
        if (kb->cursor_pos >= kb->max_len)
            kb->cursor_pos--;
        break;
    case CHARCREATE_KB_KEY_BACKSPACE:
        if (kb->cursor_pos > 0) {
            action = 1;
            kb->pending_char = 0;
            kb->cursor_pos--;
        }
        break;
    case CHARCREATE_KB_KEY_DAKUTEN:
        if (kb->cursor_pos > 0) {
            transformed = CharCreate_KbTransformChar(kb, kb->pending_char, 0, 2);
            if (transformed != kb->pending_char) {
                kb->pending_char = transformed;
                kb->cursor_pos--;
                action = 1;
            }
        }
        break;
    case CHARCREATE_KB_KEY_HANDAKUTEN:
        if (kb->cursor_pos > 0) {
            transformed = CharCreate_KbTransformChar(kb, kb->pending_char, 0, 3);
            if (transformed != kb->pending_char) {
                kb->pending_char = transformed;
                kb->cursor_pos--;
                action = 1;
            }
        }
        break;
    case CHARCREATE_KB_KEY_SHIFT:
        layout_id = CharCreate_KbGetLayoutId(kb);
        if (layout_id == 2 || layout_id == 4) {
            CharCreateKbPageEntry *entry = &kb->page_entries[kb->active_page];
            action = 4;
            if (entry->variant_idx == 0)
                entry->variant_idx = 1;
            else if (entry->variant_idx == 1)
                entry->variant_idx = 0;
        } else if (layout_id == 0 || layout_id == 1) {
            transformed = CharCreate_KbTransformChar(kb, kb->pending_char, 0, 1);
            if (transformed != kb->pending_char) {
                kb->pending_char = transformed;
                kb->cursor_pos--;
                action = 1;
            }
        }
        break;
    case CHARCREATE_KB_KEY_CONFIRM:
        if (CharCreate_KbHasNonSpaceChar(kb))
            action = 2;
        break;
    case CHARCREATE_KB_KEY_CANCEL:
        action = 3;
        break;
    case CHARCREATE_KB_KEY_NONE:
        break;
    default:
        action = 1;
        kb->pending_char = CharCreate_KbCharTableGetGlyph(CharCreate_KbGetActiveCharTable(kb, -1), key_code);
        if (kb->cursor_pos >= kb->max_len)
            kb->cursor_pos--;
        break;
    }
    kb->pending_action = OV_U32(action);
    if (action)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
