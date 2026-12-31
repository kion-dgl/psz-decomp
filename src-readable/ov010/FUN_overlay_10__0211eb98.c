// FUN_overlay_10__0211eb98 - readable. matched: src/ov010/FUN_overlay_10__0211eb98.c
/* Destroy the software-keyboard singleton, freeing text buffers, child objects, and graphics. */
#define OV_SELF_0211EB98
#include "psz_ov010.h"

struct KbOwnedTables {
    inline ~KbOwnedTables() { WifiMenu_KbTablesDtor_Ov11(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

struct KbOwnedPrompt {
    inline ~KbOwnedPrompt() { SpriteMgr_AttachObject(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

#ifdef __cplusplus
extern "C" {
#endif
char *WifiMenu_Kb_Dtor(char *kb)
{
    unsigned int inputMode = OV_U32_AT(kb, 0);
    WifiMenuBool isWide = OV10_BOOL_FALSE;

    if (inputMode <= 3) {
        if ((1U << inputMode) & 11)
            isWide = OV10_BOOL_TRUE;
    }
    if (isWide == OV10_BOOL_FALSE) {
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
    if (OV_PTR_AT(KbOwnedTables *, kb, 8)) {
        delete OV_PTR_AT(KbOwnedTables *, kb, 8);
        OV_PTR_AT(KbOwnedTables *, kb, 8) = 0;
    }
    if (OV_PTR_AT(KbOwnedPrompt *, kb, 256)) {
        delete OV_PTR_AT(KbOwnedPrompt *, kb, 256);
        OV_PTR_AT(KbOwnedPrompt *, kb, 256) = 0;
    }
    WifiMenu_Kb_ReleaseGraphics(kb);
    PaletteFade_NullCallback(kb + 176);
    UiV6_TouchMenuBaseDtor(kb + 172);
    crt_destroy_array(kb + 96, 2, 20, WifiMenu_KbCursorDtor_Ov11);
    WifiMenu_KbKeyGridDtor_Ov11(kb + 84);
    crt_destroy_array(kb + 12, 2, 24, WifiMenu_KbPageSlotDtor_Ov11);
    return kb;
}
#ifdef __cplusplus
}
#endif
