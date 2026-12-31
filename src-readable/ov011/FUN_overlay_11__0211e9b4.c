// FUN_overlay_11__0211e9b4 - readable. matched: src/ov011/FUN_overlay_11__0211e9b4.c
/* Construct the soft keyboard controller, allocate text buffers and key bank, and initialize graphics. */
#define OV_SELF_0211E9B4
#define OV011_USE_OV10_KB_SYMS
#define OV011_ARM_CRT_ARRAY
#define OV011_ARM_ZERO_BYTES
#define OV011_ARM_CPU_FILL
#include "psz_ov011.h"

CharCreateKb *CharCreate_KbCtor(CharCreateKb *kb, const unsigned int *config)
{
    void *bank_obj;
    int page_idx;
    int wide_mode;

    kb->input_mode = config[0];
    kb->initial_page_id = OV_S32(config[1]);
    kb->key_bank = 0;
    crt_construct_array(kb->page_entries, 2, 24, CharCreate_KbPageEntryCtor, CharCreate_KbPageEntryDtor);
    CharCreate_KbPageEntryCtor(&kb->action_bar_entry);
    CharCreate_KbGridCtor(&kb->action_bar_grid, 2, 1, g_CharCreate_KbActionBarCells);
    crt_construct_array(kb->cursors, 2, 20, CharCreate_KbCursorDefaultCtor, CharCreate_KbCursorDtor);
    kb->wide_buf = 0;
    kb->ascii_buf = 0;
    kb->max_len = g_CharCreate_KbModeConfigTable[kb->input_mode][0];
    kb->active_zone = 0;
    kb->active_page = 0;
    kb->reserved_state = 2;
    kb->pending_char = 0;
    kb->cursor_pos = 0;
    kb->pending_action = 0;
    kb->close_status = 0;
    G2dBgLayer_Ctor(&kb->bg_layer_ctx);
    PaletteFade_Ctor(kb->text_canvas);
    FbMem_ZeroBytes(kb->sprite_handles, 16);
    kb->page_arrow_anim = 0;
    kb->caret_blink = 0;
    kb->prompt_sprite = 0;

    bank_obj = psz_new(120);
    if (bank_obj)
        bank_obj = CharCreate_KbKeyBankCtor(bank_obj);
    kb->key_bank = bank_obj;

    wide_mode = 0;
    if (kb->input_mode <= 3u && ((1u << kb->input_mode) & CHARCREATE_KB_WIDE_MODE_MASK))
        wide_mode = 1;
    if (wide_mode == 0) {
        kb->wide_buf = 0;
        kb->ascii_buf = OV_PTR(signed char *, psz_new_array(OV_U32(kb->max_len) + 1u));
        AT1_MI_CpuFill8(kb->ascii_buf, 0, OV_U32(kb->max_len) + 1u);
    } else {
        kb->ascii_buf = 0;
        kb->wide_buf = OV_PTR(unsigned short *, psz_new_array((OV_U32(kb->max_len) + 1u) * 2u));
        AT1_MI_CpuFill16(0, kb->wide_buf, (OV_U32(kb->max_len) + 1u) * 2u);
    }

    CharCreate_KbCursorSetBounds(&kb->cursors[0], 11, 5);
    CharCreate_KbCursorSetBounds(&kb->cursors[1], 2, 1);
    kb->active_page = 0;
    for (page_idx = 0; page_idx < 2; page_idx++) {
        int layout_id = g_CharCreate_KbModeConfigTable[kb->input_mode][page_idx + 1];
        CharCreate_KbKeyBankCopyPage(kb->key_bank, &kb->page_entries[page_idx], layout_id);
        if (layout_id != -1 && layout_id == kb->initial_page_id)
            kb->active_page = page_idx;
    }
    kb->action_bar_entry.grid = &kb->action_bar_grid;
    CharCreate_KbInitGraphics(kb);
    return kb;
}
