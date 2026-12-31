// FUN_overlay_14__0211fc20 - readable. matched: src/ov014/FUN_overlay_14__0211fc20.c
/* Destruct the keyboard key bank by deleting all 6 grids and 24 character lookup tables. */
#define OV_SELF_0211FC20
#define OV014_CHARTBL_DTOR_PTR
#include "psz_ov014.h"

#ifdef __cplusplus
extern "C" {
#endif

void *MainMenu_KbKeyBankDtor(MainMenuKbKeyBankCpp *bank)
{
    int page_idx;
    int var_idx;

    for (page_idx = 0; page_idx < 6; page_idx++) {
        if (bank->grids[page_idx]) {
            delete bank->grids[page_idx];
            bank->grids[page_idx] = 0;
        }
        for (var_idx = 0; var_idx < 4; var_idx++) {
            if (bank->char_tables[page_idx][var_idx]) {
                delete bank->char_tables[page_idx][var_idx];
                bank->char_tables[page_idx][var_idx] = 0;
            }
        }
    }
    return bank;
}

#ifdef __cplusplus
}
#endif
