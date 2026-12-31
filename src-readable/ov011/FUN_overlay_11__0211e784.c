// FUN_overlay_11__0211e784 - readable. matched: src/ov011/FUN_overlay_11__0211e784.c
/* Copy a keyboard page's grid and 4 glyph table pointers from the key bank into a page entry. */
#define OV_SELF_0211E784
#include "psz_ov011.h"

void CharCreate_KbKeyBankCopyPage(CharCreateKbKeyBank *bank, CharCreateKbPageEntry *entry, int page_idx)
{
    if (page_idx >= 0 && page_idx < 6) {
        int slot_idx;
        entry->grid = bank->grids[page_idx];
        for (slot_idx = 0; slot_idx < 4; slot_idx++) {
            void *table_ptr = bank->char_tables[page_idx][slot_idx];
            if (slot_idx >= 0 && slot_idx < 4)
                entry->char_tables[slot_idx] = table_ptr;
        }
    }
}
