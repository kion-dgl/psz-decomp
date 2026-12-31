// FUN_overlay_14__0211fb2c - readable. matched: src/ov014/FUN_overlay_14__0211fb2c.c
/* Construct the keyboard key bank with 6 keycode grids (11x5) and 6x4 character lookup tables. */
#define OV_SELF_0211FB2C
#include "psz_ov014.h"

MainMenuKbKeyBank *MainMenu_KbKeyBankCtor(MainMenuKbKeyBank *bank)
{
    MainMenuKbPageTableSet table_set;
    int page_idx;
    int col_idx, row_idx;

    FbMem_ZeroBytes(bank->grids, 24);
    FbMem_ZeroBytes(bank->char_tables, 96);
    table_set = g_MainMenu_KbPageCharTables;

    for (page_idx = 0; page_idx < 6; page_idx++) {
        void *grid_obj = psz_new(12);
        int var_idx;
        if (grid_obj)
            grid_obj = MainMenu_KbGridCtor(grid_obj, 11, 5, 0);
        bank->grids[page_idx] = grid_obj;

        for (col_idx = 0; col_idx < 11; col_idx++) {
            for (row_idx = 0; row_idx < 5; row_idx++) {
                if (col_idx < 10) {
                    unsigned int key_code = OV_U16(10 * row_idx + col_idx);
                    if (OV_S32(key_code) >= g_MainMenu_KbPageGlyphCounts[page_idx])
                        key_code = MAINMENU_KB_KEY_NONE;
                    MainMenu_KbGridSetCell(bank->grids[page_idx], col_idx, row_idx, key_code);
                } else
                    MainMenu_KbGridSetCell(bank->grids[page_idx], col_idx, row_idx, g_MainMenu_KbPageSpecialCols[page_idx][row_idx]);
            }
        }
        for (var_idx = 0; var_idx < 4; var_idx++) {
            unsigned int *tbl_obj = OV_PTR(unsigned int *, psz_new(8));
            if (tbl_obj)
                tbl_obj = MainMenu_KbCharTableCtor(tbl_obj, OV_U32(g_MainMenu_KbPageGlyphCounts[page_idx]), OV_S32(table_set.tables[page_idx][var_idx]));
            bank->char_tables[page_idx][var_idx] = tbl_obj;
        }
    }
    return bank;
}
