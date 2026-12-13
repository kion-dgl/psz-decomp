// FUN_overlay_11__0211eb98 - readable. matched: src/ov011/FUN_overlay_11__0211eb98.c
/* Destruct the soft keyboard controller, releasing buffers, key bank, sprites, and subobjects. */
#define OV_SELF_0211EB98
#include "psz_ov011.h"

#ifdef __cplusplus
extern "C" {
#endif

CharCreateKb *CharCreate_KbDtor(CharCreateKb *kb)
{
    unsigned int mode = kb->input_mode;
    CharCreateBoolEnum is_wide = OV011_BOOL_FALSE;
    if (mode <= 3u) {
        if ((1u << mode) & CHARCREATE_KB_WIDE_MODE_MASK)
            is_wide = OV011_BOOL_TRUE;
    }
    if (is_wide == OV011_BOOL_FALSE) {
        if (kb->ascii_buf) {
            psz_delete_buf(kb->ascii_buf);
            kb->ascii_buf = 0;
        }
    } else {
        if (kb->wide_buf) {
            psz_delete_buf(kb->wide_buf);
            kb->wide_buf = 0;
        }
    }
    if (kb->key_bank) {
        delete OV_PTR(CharCreateKbBankObj *, kb->key_bank);
        kb->key_bank = 0;
    }
    if (kb->prompt_sprite) {
        delete OV_PTR(CharCreatePromptSpriteObj *, kb->prompt_sprite);
        kb->prompt_sprite = 0;
    }
    CharCreate_KbReleaseGraphics(kb);
    PaletteFade_NullCallback(kb->text_canvas);
    UiV6_TouchMenuBaseDtor(&kb->bg_layer_ctx);
    crt_destroy_array(kb->cursors, 2, 20, CharCreate_KbCursorDtor);
    CharCreate_KbGridDtor(&kb->action_bar_grid);
    crt_destroy_array(kb->page_entries, 2, 24, CharCreate_KbPageEntryDtor);
    return kb;
}

#ifdef __cplusplus
}
#endif
