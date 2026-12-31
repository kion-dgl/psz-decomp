// FUN_overlay_18__02120e10 - readable. matched: src/ov018/FUN_overlay_18__02120e10.c
/* Copy the key grid and 4 glyph table pointers for a keyboard page into a page entry. */
#define OV_SELF_02120E10
#include "psz_ov018.h"

void WirelessMenu_KbKeyBankCopyPage(unsigned int *bank_words, unsigned int *out_entry, int page_idx)
{
    if (page_idx >= 0 && page_idx < 6) {
        int variant_idx;
        out_entry[0] = bank_words[page_idx];
        for (variant_idx = 0; variant_idx < 4; variant_idx++) {
            unsigned int tbl_ptr = OV_U32_AT(OV_OFF_PTR(OV_OFF_PTR(bank_words, page_idx * 16), variant_idx * 4), 24);
            if (variant_idx >= 0 && variant_idx < 4)
                out_entry[variant_idx + 1] = tbl_ptr;
        }
    }
}
