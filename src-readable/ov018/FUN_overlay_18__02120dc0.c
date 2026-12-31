// FUN_overlay_18__02120dc0 - readable. matched: src/ov018/FUN_overlay_18__02120dc0.c
/* Destroy all 6 page key grids and 24 glyph table entries owned by the keyboard key bank. */
#define OV_SELF_02120DC0
#include "psz_ov018.h"

#ifdef __cplusplus
struct WirelessMenuKbGridHolder {
    inline ~WirelessMenuKbGridHolder() { WirelessMenu_KbGridDtor(this); }
    inline void operator delete(void *mem) { psz_delete(mem); }
};

struct WirelessMenuKbTblHolder {
    inline ~WirelessMenuKbTblHolder() {}
    inline void operator delete(void *mem) { psz_delete(mem); }
};

struct WirelessMenuKbBankHolder {
    WirelessMenuKbGridHolder *grids[6];
    WirelessMenuKbTblHolder *char_tables[6][4];
};

extern "C" {
#endif

WirelessMenuKbBankHolder *WirelessMenu_KbKeyBankDtor(WirelessMenuKbBankHolder *bank)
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
