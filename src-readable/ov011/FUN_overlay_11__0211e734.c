// FUN_overlay_11__0211e734 - readable. matched: src/ov011/FUN_overlay_11__0211e734.c
/* Destruct the soft keyboard key bank, freeing all 6 grids and 24 glyph tables. */
#define OV_SELF_0211E734
#define OV011_USE_OV10_KB_SYMS
#define OV011_KB_GRID_DTOR_VOID
#include "psz_ov011.h"

#ifdef __cplusplus
extern "C" {
#endif

CharCreateKbKeyBankCpp *CharCreate_KbKeyBankDtor(CharCreateKbKeyBankCpp *bank)
{
    for (int page_idx = 0; page_idx < 6; page_idx++) {
        if (bank->grids[page_idx]) {
            delete bank->grids[page_idx];
            bank->grids[page_idx] = 0;
        }
        for (int variant_idx = 0; variant_idx < 4; variant_idx++) {
            if (bank->char_tables[page_idx][variant_idx]) {
                delete bank->char_tables[page_idx][variant_idx];
                bank->char_tables[page_idx][variant_idx] = 0;
            }
        }
    }
    return bank;
}

#ifdef __cplusplus
}
#endif
