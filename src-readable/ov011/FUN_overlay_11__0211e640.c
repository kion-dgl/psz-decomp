// FUN_overlay_11__0211e640 - readable. matched: src/ov011/FUN_overlay_11__0211e640.c
/* Construct the soft keyboard key bank, allocating all 6 page grids and 24 glyph tables. */
#define OV_SELF_0211E640
#define OV011_USE_OV10_KB_SYMS
#include "psz_ov011.h"

CharCreateKbKeyBank *CharCreate_KbKeyBankCtor(CharCreateKbKeyBank *bank)
{
    CharCreateKbTableSet table_ptrs;
    int page_idx, col_idx, row_idx, variant_idx;

    FbMem_ZeroBytes(bank->grids, 24);
    FbMem_ZeroBytes(bank->char_tables, 96);
    table_ptrs = g_CharCreate_KbPageCharTables;
    for (page_idx = 0; page_idx < 6; page_idx++) {
        void *grid_obj = psz_new(12);
        if (grid_obj)
            grid_obj = CharCreate_KbGridCtor(grid_obj, 11, 5, 0);
        bank->grids[page_idx] = grid_obj;
        for (col_idx = 0; col_idx < 11; col_idx++) {
            for (row_idx = 0; row_idx < 5; row_idx++) {
                if (col_idx < 10) {
                    unsigned int key_code = OV_U16(10 * row_idx + col_idx);
                    if (OV_S32(key_code) >= g_CharCreate_KbPageGlyphCounts[page_idx])
                        key_code = CHARCREATE_KB_KEY_NONE;
                    CharCreate_KbGridSetCell(bank->grids[page_idx], col_idx, row_idx, key_code);
                } else {
                    CharCreate_KbGridSetCell(bank->grids[page_idx], col_idx, row_idx,
                                             g_CharCreate_KbPageSpecialCols[page_idx][row_idx]);
                }
            }
        }
        for (variant_idx = 0; variant_idx < 4; variant_idx++) {
            unsigned int *table_obj = OV_PTR(unsigned int *, psz_new(8));
            if (table_obj) {
                table_obj[0] = table_ptrs.tables[page_idx][variant_idx];
                table_obj[1] = g_CharCreate_KbPageGlyphCounts[page_idx];
            }
            bank->char_tables[page_idx][variant_idx] = table_obj;
        }
    }
    return bank;
}
