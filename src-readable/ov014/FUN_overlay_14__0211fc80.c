// FUN_overlay_14__0211fc80 - readable. matched: src/ov014/FUN_overlay_14__0211fc80.c
/* Copy a page's grid pointer and four character-table pointers from the key bank to a page entry. */
#define OV_SELF_0211FC80
#include "psz_ov014.h"

void MainMenu_KbKeyBankCopyPage(MainMenuKbKeyBank *bank, MainMenuKbPageEntry *out_entry, int page_idx)
{
    if (page_idx >= 0 && page_idx < 6) {
        int var_idx;
        out_entry->grid = bank->grids[page_idx];
        for (var_idx = 0; var_idx < 4; var_idx++) {
            void *tbl_ptr = bank->char_tables[page_idx][var_idx];
            if (var_idx >= 0 && var_idx < 4)
                out_entry->char_tables[var_idx] = tbl_ptr;
        }
    }
}
