// FUN_overlay_18__02121224 - readable. matched: src/ov018/FUN_overlay_18__02121224.c
/* Destroy the soft keyboard text buffer, key bank, prompt sprite, VRAM assets, and sub-arrays. */
#define OV_SELF_02121224
#include "psz_ov018.h"

#ifdef __cplusplus
struct WirelessMenuKbBankDeleter {
    inline ~WirelessMenuKbBankDeleter() { WirelessMenu_KbKeyBankDtor(this); }
    inline void operator delete(void *mem) { psz_delete(mem); }
};

struct WirelessMenuKbPromptDeleter {
    inline ~WirelessMenuKbPromptDeleter() { SpriteMgr_AttachObject(this); }
    inline void operator delete(void *mem) { psz_delete(mem); }
};

extern "C" {
#endif

char *WirelessMenu_KbDtor(char *kb)
{
    unsigned int kb_mode = OV_U32_AT(kb, 0);
    WirelessMenuBoolEnum is_wide = OV018_BOOL_FALSE;
    if (kb_mode <= 3) {
        if ((1u << kb_mode) & WIRELESSMENU_KB_WIDE_MODE_MASK)
            is_wide = OV018_BOOL_TRUE;
    }
    if (is_wide == OV018_BOOL_FALSE) {
        if (OV_VPTR_AT(kb, 140)) {
            psz_delete_buf(OV_VPTR_AT(kb, 140));
            OV_VPTR_AT(kb, 140) = 0;
        }
    } else {
        if (OV_VPTR_AT(kb, 136)) {
            psz_delete_buf(OV_VPTR_AT(kb, 136));
            OV_VPTR_AT(kb, 136) = 0;
        }
    }
    if (OV_PTR_AT(WirelessMenuKbBankDeleter *, kb, 8)) {
        delete OV_PTR_AT(WirelessMenuKbBankDeleter *, kb, 8);
        OV_PTR_AT(WirelessMenuKbBankDeleter *, kb, 8) = 0;
    }
    if (OV_PTR_AT(WirelessMenuKbPromptDeleter *, kb, 256)) {
        delete OV_PTR_AT(WirelessMenuKbPromptDeleter *, kb, 256);
        OV_PTR_AT(WirelessMenuKbPromptDeleter *, kb, 256) = 0;
    }
    WirelessMenu_KbReleaseGraphics(kb);
    PaletteFade_NullCallback(kb + 176);
    UiV6_TouchMenuBaseDtor(kb + 172);
    crt_destroy_array(kb + 96, 2, 20, WirelessMenu_KbCursorDtor);
    WirelessMenu_KbGridDtor(kb + 84);
    crt_destroy_array(kb + 12, 2, 24, WirelessMenu_KbPageEntryDtor);
    return kb;
}

#ifdef __cplusplus
}
#endif
