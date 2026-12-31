// FUN_overlay_14__0211e89c - readable. matched: src/ov014/FUN_overlay_14__0211e89c.c
/* Destruct the soft keyboard controller, releasing buffers, key bank, sprites, and subobjects. */
#define OV_SELF_0211E89C
#define OV014_DESTROY_ARR_FN
#include "psz_ov014.h"

#ifdef __cplusplus
extern "C" {
#endif

MainMenuKb *MainMenu_KbDtor(MainMenuKb *kb)
{
    unsigned int mode = kb->input_mode;
    enum { WIDE_NO = 0, WIDE_YES = 1 } is_wide = WIDE_NO;
    if (mode <= 3u) {
        if ((1u << mode) & MAINMENU_KB_WIDE_MODE_MASK)
            is_wide = WIDE_YES;
    }
    if (is_wide == WIDE_NO) {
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
        delete OV_PTR(MainMenuKbBankObj *, kb->key_bank);
        kb->key_bank = 0;
    }
    if (kb->prompt_sprite) {
        delete OV_PTR(MainMenuPromptSpriteObj *, kb->prompt_sprite);
        kb->prompt_sprite = 0;
    }
    MainMenu_KbReleaseGraphics(kb);
    PaletteFade_NullCallback(kb->text_canvas);
    UiV6_TouchMenuBaseDtor(&kb->bg_layer_ctx);
    crt_destroy_array(kb->cursors, 2, 20, MainMenu_KbCursorDtor);
    MainMenu_KbGridDtor(&kb->action_bar_grid);
    crt_destroy_array(kb->page_entries, 2, 24, MainMenu_KbPageEntryDtor);
    return kb;
}

#ifdef __cplusplus
}
#endif
