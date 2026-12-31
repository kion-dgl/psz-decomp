// FUN_overlay_18__02120ccc - readable. matched: src/ov018/FUN_overlay_18__02120ccc.c
/* Construct the 6-page keyboard key bank, allocating 11x5 key grids and 4 glyph tables per page. */
#define OV_SELF_02120CCC
#include "psz_ov018.h"

WirelessMenuKbKeyBank *WirelessMenu_KbKeyBankCtor(WirelessMenuKbKeyBank *bank)
{
    WirelessMenuKbTableSet page_tables;
    int page_idx, col, row, variant_idx;
    FbMem_ZeroBytes(bank->grids, 24);
    FbMem_ZeroBytes(bank->char_tables, 96);
    page_tables = g_WirelessMenu_KbPageCharTables;
    for (page_idx = 0; page_idx < 6; page_idx++) {
        void *grid = psz_new(12);
        if (grid)
            grid = WirelessMenu_KbGridCtor(grid, 11, 5, 0);
        bank->grids[page_idx] = grid;
        for (col = 0; col < 11; col++) {
            for (row = 0; row < 5; row++) {
                if (col < 10) {
                    unsigned int key_code = OV_U16(10 * row + col);
                    if (OV_INT(key_code) >= g_WirelessMenu_KbPageGlyphCounts[page_idx])
                        key_code = WIRELESSMENU_KB_KEY_NONE;
                    WirelessMenu_KbGridSetCell(bank->grids[page_idx], col, row, key_code);
                } else
                    WirelessMenu_KbGridSetCell(bank->grids[page_idx], col, row,
                                               g_WirelessMenu_KbPageSpecialCols[page_idx][row]);
            }
        }
        for (variant_idx = 0; variant_idx < 4; variant_idx++) {
            unsigned int *char_tbl = OV_PTR(unsigned int *, psz_new(8));
            if (char_tbl) {
                char_tbl[0] = page_tables.pages[page_idx][variant_idx];
                char_tbl[1] = g_WirelessMenu_KbPageGlyphCounts[page_idx];
            }
            bank->char_tables[page_idx][variant_idx] = char_tbl;
        }
    }
    return bank;
}
